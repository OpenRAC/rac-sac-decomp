#!/usr/bin/env python3
"""Find where the functions of the boot executable begin, from its control flow.

A word of the data sections that happens to hold a code address is weak
evidence for a function: it can be the entry of a `switch` jump table, a row of
the exception table, or a plain number.  This module tells these apart.

* **Certain starts** are the targets of direct calls, the exported symbols of
  the boot (its SNR2 table, read by the module loader) and the entry point.
  They always begin a unit.
* **Possible starts** are the other code addresses found in the data.  One of
  them is refused, and its unit joined to the one before it, only when the code
  proves that it lies inside a function:
  - `span`: a branch, a local jump, a `switch` or a row of the exception table
    connects code before the address with the address or code after it;
  - `slot`: the address is the delay slot of a branch or a jump;
  - `fall`: the instruction before it runs on into it;
  - `frame`: a call precedes it (which may not return, so running on is no
    proof), and the code there releases a stack frame that it never opened.
* **Unreferenced starts**: code after an unconditional transfer that nothing
  connects with the code before it is another function, when it is aligned to
  8 bytes as the compiler aligns functions.

A connection never reaches across a certain start.
"""

from __future__ import annotations

import bisect
import struct
from dataclasses import dataclass, field
from typing import Callable, Iterable

from function_inventory import SWITCH_WINDOW, branch_target, signed16
from rel import HEADER, MAGIC, SYMBOL

WORD = struct.Struct("<I")
JR_RA = 0x03E00008
ERET = 0x42000018
FUNCTION_ALIGNMENT = 8
STACK_ADJUST = 0x27BD          # addiu $sp, $sp, n
LOAD_RA = 0xDFBF               # ld $ra, n($sp)
EXCEPTION_END = 0xFFFFFFFF


@dataclass
class Bounds:
    """The starts of the functions, and why each other candidate was refused or added."""

    starts: set[int]
    joined: dict[int, str] = field(default_factory=dict)       # refused start -> reason
    found: set[int] = field(default_factory=set)               # unreferenced starts
    accepted_inside: set[int] = field(default_factory=set)     # kept for an accepted body
    unresolved: list[int] = field(default_factory=list)        # computed jumps without a table
    lows: list[int] = field(default_factory=list)              # the spans of connected code,
    highs: list[int] = field(default_factory=list)             # without overlaps

    def connected(self, address: int) -> bool:
        """Whether the control flow ties code before the address to it or to code after it."""
        index = bisect.bisect_left(self.lows, address) - 1
        return index >= 0 and address <= self.highs[index]


def exported(sections: list[dict], data: bytes, base: int, end: int) -> dict[int, str]:
    """The symbols that the boot exports to the modules, by code address.

    The boot carries the header and the symbol table of an SNR2 module in one
    of its data sections; unlike a module's, their addresses are absolute.
    """
    for section in sections:
        offset, size = int(section["file_offset"]), int(section["size"])
        if size < HEADER.size or offset + size > len(data) \
                or WORD.unpack_from(data, offset)[0] != MAGIC:
            continue
        origin = int(str(section["virtual_address"]), 16)
        header = HEADER.unpack_from(data, offset)
        table, count = header[3] - origin, header[4]
        if table < 0 or table + count * SYMBOL.size > size:
            raise ValueError("the symbol table of the boot leaves its section")
        found: dict[int, str] = {}
        for index in range(count):
            name_at, address, *_rest = SYMBOL.unpack_from(data, offset + table
                                                          + index * SYMBOL.size)
            if base <= address < end:
                at = offset + name_at - origin
                name = data[at:data.index(b"\0", at)].decode("ascii")
                found.setdefault(address, name)
        return found
    return {}


def exception_rows(table: bytes) -> list[tuple[int, int]]:
    """(start of the guarded code, its handler) of each row of a .gcc_except_table.

    A row holds three addresses of one function: the start and the end of the
    guarded code, and the handler.  Two words of ones end each group of rows.
    """
    words = [WORD.unpack_from(table, at)[0] for at in range(0, len(table) - 3, 4)]
    rows, at = [], 0
    while at < len(words):
        if words[at] == EXCEPTION_END:
            at += 2
        elif at + 3 <= len(words):
            rows.append((words[at], words[at + 2]))
            at += 3
        else:
            break
    return rows


class Code:
    """The words of a linked code section."""

    def __init__(self, base: int, text: bytes) -> None:
        self.base, self.text, self.end = base, text, base + len(text) // 4 * 4

    def word(self, address: int) -> int:
        return WORD.unpack_from(self.text, address - self.base)[0]

    def branch(self, site: int) -> int | None:
        """The target of a branch or of a `j` (not of a call) inside the section."""
        word = self.word(site)
        if word >> 26 == 0x03:
            return None
        target = branch_target(word, site)
        return target if target is not None and self.base <= target < self.end else None

    def is_register_jump(self, site: int) -> bool:
        word = self.word(site)
        return word & 0xFC1FFFFF == 0x00000008 and word != JR_RA

    def is_call(self, site: int) -> bool:
        word = self.word(site)
        return word >> 26 == 0x03 or word & 0xFC00003F == 0x00000009

    def leaves(self, site: int) -> bool:
        """An unconditional transfer: the code after its delay slot is not run next."""
        word = self.word(site)
        return (word & 0xFC1FFFFF == 0x00000008 or word >> 26 == 0x02
                or word >> 16 in (0x1000, 0x0401) or word == ERET)

    def has_slot(self, site: int) -> bool:
        """A branch, a jump or a call: the next word is its delay slot."""
        word = self.word(site)
        return (word & 0xFC1FFFFF == 0x00000008 or word >> 26 == 0x02 or self.is_call(site)
                or branch_target(word, site) is not None)

    def switch(self, site: int, read: Callable[[int, int], bytes | None]) -> list[int] | None:
        """The labels of the `switch` whose `jr` is at `site`, or None.

        The compiler loads the target from a table: `lui`/`addiu` build its
        address, `addu` adds the scaled index, `lw` reads the entry, and a
        `sltiu` before them bounds the index.
        """
        def writer(register: int, before: int, floor: int) -> int | None:
            """The nearest instruction before `before` that sets the register."""
            for at in range(before - 4, floor - 4, -4):
                word = self.word(at)
                opcode = word >> 26
                target = (word >> 11) & 31 if opcode == 0 else (word >> 16) & 31
                if (opcode in (0x00, 0x09, 0x0F, 0x23)) and target == register:
                    return at
            return None

        floor = max(self.base, site - 4 * SWITCH_WINDOW)
        load = writer((self.word(site) >> 21) & 31, site, floor)
        if load is None or self.word(load) >> 26 != 0x23:
            return None
        total = writer((self.word(load) >> 21) & 31, load, floor)
        if total is None or self.word(total) & 0xFC0007FF != 0x00000021:
            return None
        table = None
        for shift in (16, 21):
            low = writer((self.word(total) >> shift) & 31, total, floor)
            if low is None or self.word(low) >> 26 != 0x09:
                continue
            high = writer((self.word(low) >> 21) & 31, low, floor)
            if high is not None and self.word(high) >> 26 == 0x0F:
                table = ((self.word(high) & 0xFFFF) << 16) + signed16(self.word(low)) \
                    + signed16(self.word(load))
                break
        if table is None or table % 4:
            return None
        # The scheduler can move the bound away from the jump: allow it more room.
        floor = max(self.base, site - 8 * SWITCH_WINDOW)
        bound = next((at for at in range(site - 4, floor - 4, -4)
                      if self.word(at) >> 26 == 0x0B), None)
        count = self.word(bound) & 0xFFFF if bound is not None else 0
        entries = read(table, 4 * count) if count else None
        if entries is None:
            return None
        labels = [WORD.unpack_from(entries, at)[0] for at in range(0, 4 * count, 4)]
        if any(label % 4 or not self.base <= label < self.end for label in labels):
            return None
        return labels


def _connections(code: Code, certain: list[int], read: Callable[[int, int], bytes | None],
                 exceptions: Iterable[tuple[int, int]]) -> tuple[list[tuple[int, int]], list[int]]:
    """((low, high) spans of connected code, computed jumps without a known table)."""
    def owner(address: int) -> int:
        return bisect.bisect_right(certain, address)

    spans, unresolved = [], []
    for site in range(code.base, code.end, 4):
        if code.is_register_jump(site):
            labels = code.switch(site, read)
            if labels is None or any(owner(label) != owner(site) for label in labels):
                unresolved.append(site)
            else:
                spans.append((min(site, *labels), max(site, *labels)))
            continue
        target = code.branch(site)
        if target is not None and owner(target) == owner(site) \
                and not (code.word(site) >> 26 == 0x02 and target in certain):
            spans.append((min(site, target), max(site, target)))
    spans += [(min(row), max(row)) for row in exceptions
              if all(code.base <= item < code.end for item in row) and owner(row[0]) == owner(row[1])]
    return spans, unresolved


def _merged(spans: list[tuple[int, int]]) -> tuple[list[int], list[int]]:
    """The spans without overlaps, as sorted lows and highs."""
    lows: list[int] = []
    highs: list[int] = []
    for low, high in sorted(spans):
        if lows and low < highs[-1]:
            highs[-1] = max(highs[-1], high)
        else:
            lows.append(low)
            highs.append(high)
    return lows, highs


def _releases_foreign_frame(code: Code, start: int, limit: int) -> bool:
    """Whether the code at `start` closes a stack frame that it did not open."""
    for at in range(start, limit, 4):
        word = code.word(at)
        if word >> 16 == STACK_ADJUST:
            return signed16(word) > 0
        if word >> 16 == LOAD_RA:
            return True
        if word == JR_RA:
            slot = code.word(at + 4) if at + 4 < limit else 0
            return slot >> 16 == STACK_ADJUST and signed16(slot) > 0
    return False


def inside(code: Code, address: int, limit: int) -> str:
    """Why the straight-line code before a possible start runs into it, or ''."""
    if code.has_slot(address - 4):
        return "slot"
    last = address - 4
    while last > code.base and code.word(last) == 0:
        last -= 4
    for site in (last, last - 4):       # the transfer itself, or its delay slot
        if site < code.base:
            continue
        if code.leaves(site):
            return ""
        if code.is_call(site):
            return "frame" if _releases_foreign_frame(code, address, limit) else ""
    if code.word(last) == 0 or code.word(last) & 0xFC00003F in (0x0C, 0x0D):
        return ""                        # nothing before it, or a syscall/break
    return "fall"


def find_bounds(base: int, text: bytes, certain: set[int], possible: set[int],
                read: Callable[[int, int], bytes | None],
                exceptions: Iterable[tuple[int, int]] = (),
                accepted: Iterable[tuple[int, int]] = ()) -> Bounds:
    """The starts of the functions of a linked code section.

    `read(address, size)` returns bytes of the read-only data, `accepted` holds
    the (address, size) of the proved bodies: a start or an end of one of them
    stays a boundary, and no new start is made inside one.
    """
    code = Code(base, text)
    certain = {base, *certain}
    ordered = sorted(certain)
    spans, unresolved = _connections(code, ordered, read, exceptions)
    lows, highs = _merged(spans)

    def next_certain(address: int) -> int:
        index = bisect.bisect_right(ordered, address)
        return ordered[index] if index < len(ordered) else code.end

    accepted = sorted(accepted)
    accepted_starts = {start for start, _size in accepted}
    accepted_ends = {start + size for start, size in accepted}
    result = Bounds(set(certain), unresolved=unresolved, lows=lows, highs=highs)
    for address in sorted(possible - certain):
        reason = "span" if result.connected(address) \
            else inside(code, address, next_certain(address))
        if reason and address not in accepted_starts | accepted_ends:
            result.joined[address] = reason
        else:
            result.starts.add(address)
            if reason:
                result.accepted_inside.add(address)

    # A computed jump without a known table can reach any code around it.
    unknown = {bisect.bisect_right(ordered, site) for site in unresolved}
    first = [start for start, _size in accepted]
    for site in range(base, code.end - 8, 4):
        # The code after an `eret` can be where the exception return resumes.
        if not code.leaves(site) or code.word(site) == ERET \
                or bisect.bisect_right(ordered, site) in unknown:
            continue
        address = site + 8
        limit = next_certain(site)
        while address < limit and code.word(address) == 0:
            address += 4
        if address >= limit or address % FUNCTION_ALIGNMENT or address in result.starts \
                or result.connected(address):
            continue
        index = bisect.bisect_right(first, address) - 1
        if index >= 0 and first[index] < address < sum(accepted[index]):
            continue
        result.starts.add(address)
        result.found.add(address)
        result.joined.pop(address, None)
    return result
