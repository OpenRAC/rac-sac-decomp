#!/usr/bin/env python3
"""Find where the functions of a level module begin and end, from facts of the module.

This is the rule of the boot executable (`tools/boot_bounds.py`) with the
evidence that an SNR2 module carries: its relocations and its symbols.

* **Certain starts** are the targets of the relocated calls (`jal`) and the
  exported symbols.  `_dll_text_end` is not one: the linker makes it, its value
  is the size of the code (`tools/code_intervals.py`), and as an address it
  falls in the middle of a function.
* A **relocated jump** (`j`) to another function is a tail call, and its target
  is a certain start too, unless the code before the target runs on into it:
  then it is a label of a hand-written function.
* **Possible starts** are the other code addresses that a relocation makes: a
  pointer in the data (without the labels of a `switch`), and an address that
  the code builds with a `lui`/`addiu` pair, which is how it passes a callback.
  One of them is refused only when the code proves that it lies inside a
  function (`span`, `slot`, `fall`, `frame` in `tools/boot_bounds.py`).
* **Unreferenced starts**: code after an unconditional transfer that nothing
  connects with the code before it is another function, when it is aligned to
  8 bytes as the compiler aligns functions.
* A function **goes on after its last return** when a branch, a jump or a
  `switch` ties the code behind that return to the code before it.  A function
  without a return ends with an unconditional transfer.

A proved body keeps its unit: no new start is made inside one.
"""

from __future__ import annotations

import bisect
import struct
from collections.abc import Iterable
from dataclasses import dataclass, field

from boot_bounds import Bounds, Code, find_bounds, inside
from code_intervals import TEXT_SIZE_SYMBOL
from function_inventory import (CODE_START, JR_RA, export_names, module_tables, signed16,
                                switch_labels)
from function_units import trailing_zero
from rel import HEADER, iter_packed_relocations

WORD = struct.Struct("<I")
JUMP = 0x02                     # the opcode of `j`; `jal` is 3


@dataclass
class Evidence:
    """The code addresses that the relocations and the symbols of a module name."""

    calls: set[int] = field(default_factory=set)
    jumps: set[int] = field(default_factory=set)
    pointers: set[int] = field(default_factory=set)        # words of the data
    addresses: set[int] = field(default_factory=set)       # built by the code
    exports: set[int] = field(default_factory=set)


def evidence(data: bytes, code_end: int) -> Evidence:
    """Collect the evidence for the starts of the functions of one module."""
    relocs, targets, pointers = module_tables(data)
    found = Evidence()
    found.exports = {address for address, name in export_names(data).items()
                     if name != TEXT_SIZE_SYMBOL}
    header = HEADER.unpack_from(data)

    def word(site: int) -> int:
        return WORD.unpack_from(data, site)[0]

    for row in iter_packed_relocations(data, header[13], header[1]):
        if row.kind == 1:
            found.addresses.add(((word(row.site) & 0xFFFF) << 16)
                                + signed16(word(row.low_site)))
        elif row.kind == 2 and word(row.site) >> 26 == JUMP:
            found.jumps.add((word(row.site) & 0x03FFFFFF) << 2)
        elif row.kind == 2:
            found.calls.add((word(row.site) & 0x03FFFFFF) << 2)
    # The named relocations reach an exported symbol: it is a start by itself.
    found.exports |= targets - found.calls - found.jumps
    boundaries = sorted(address for address in found.calls | found.exports
                        if CODE_START <= address < code_end)
    found.pointers = pointers - switch_labels(data, code_end, relocs, boundaries)
    for name in ("calls", "jumps", "pointers", "addresses", "exports"):
        setattr(found, name, {address for address in getattr(found, name)
                              if CODE_START <= address < code_end and address % 4 == 0})
    return found


def module_bounds(data: bytes, code_end: int, known: Evidence,
                  accepted: Iterable[tuple[int, int]] = ()) -> tuple[Code, Bounds]:
    """The code of one module and the starts of its functions.

    `accepted` holds the (offset, size) of the proved bodies.
    """
    text = data[CODE_START:code_end]
    code = Code(CODE_START, text)
    certain = known.calls | known.exports
    ordered = sorted(certain | {code_end})
    possible = known.pointers | known.addresses
    for target in sorted(known.jumps - certain):
        if inside(code, target, ordered[bisect.bisect_right(ordered, target)]):
            possible.add(target)
        else:
            certain.add(target)
    bodies = sorted(accepted)
    first = [start for start, _size in bodies]

    def in_body(address: int) -> bool:
        index = bisect.bisect_left(first, address) - 1
        return index >= 0 and address < sum(bodies[index])

    def read(address: int, size: int) -> bytes | None:
        return data[address:address + size] if 0 <= address <= len(data) - size else None

    return code, find_bounds(CODE_START, text, certain,
                             {address for address in possible if not in_body(address)},
                             read, accepted=bodies)


def body_end(code: Code, bounds: Bounds, start: int, limit: int) -> int | None:
    """The end of the function that begins at `start`, before the next start `limit`.

    None means that the code does not show it: the last instruction before the
    zero padding is a call that may not return.
    """
    last = limit - trailing_zero(code.text, start - code.base, limit - code.base)
    returned = next((site for site in range(limit - 8, start - 4, -4)
                     if code.word(site) == JR_RA), None)
    if returned is not None:
        tail = next((at for at in range(returned + 8, last, 4) if code.word(at)), None)
        return returned + 8 if tail is None or not bounds.connected(tail) else last
    return last if last - 8 >= start and code.leaves(last - 8) else None
