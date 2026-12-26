#!/usr/bin/env python3
"""Compare the object of a C++ source with static objects with the retail module.

GCC 2.95 gives such a file two functions: the initializer, whose parameters
are ``__initialize_p`` and ``__priority``, and ``_GLOBAL_$I$<name>``, which
calls it with (1, 65535).  The unit is the initializer.  Its object also
holds the static objects themselves, as zero-filled data, and the
constructors that the compiler made for them.  An ordinary body has none of
these, so the gates compare a start-up object here:

* every word of the initializer equals the retail word, and the relocations
  agree site by site; an object of the file counts as the name it has, which
  must lie at the address the retail code uses;
* the constructors behind the initializer equal the retail code behind it,
  and ``_GLOBAL_$I$...`` equals the one retail function that calls it;
* every zero-filled object fits the retail data: zero bytes without a
  relocation, no other object and no exported symbol inside, and no bytes
  behind it that nothing in the module refers to;
* anything else is refused: initialized data, read-only data, another
  function, an object that the initializer does not touch.

Where the retail module leaves the size of an object open, the result says so
in a note.  Alignment hides a difference of less than 8 bytes.
"""

from __future__ import annotations

import bisect
import hashlib
import re
import struct
import sys
from dataclasses import dataclass, field
from functools import cached_property, lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

from function_inventory import module_tables  # noqa: E402
from function_units import file_stem  # noqa: E402
from level_names import module_tag  # noqa: E402
from rel import HEADER, iter_packed_relocations, parse_module  # noqa: E402

WORD = struct.Struct("<I")
R_32, R_26, R_HI16, R_LO16 = 2, 4, 5, 6
PACKED = {0: R_LO16, 1: R_HI16, 2: R_26, 3: R_32}
KIND = {R_32: "R_MIPS_32", R_26: "R_MIPS_26", R_HI16: "R_MIPS_HI16", R_LO16: "R_MIPS_LO16"}
SHT_SYMTAB, SHT_RELA, SHT_NOBITS, SHT_REL, SHF_ALLOC = 2, 4, 8, 9, 2
STT_FUNC, STT_SECTION = 2, 3
SHN_COMMON = 0xFFF2
DATA_SECTIONS = {".data", ".bss", ".sbss", ".sdata"}
CALLER = "_GLOBAL_$I$"
# GCC 2.95 names a constructor "__" and the class: a length, a nested or a template name.
CONSTRUCTOR = re.compile(r"__(\d|Q[\d_]|t\d)")
# A name of ours carries its address: D_L01_254B30, or a description of the data in
# place of the D, mobyLevels_L01_254B30, which needs the tag of the module.
LOCAL_NAME = re.compile(r"(?:(?:func|D)_|[a-z]\w*?_(?=(?:FE|L\d\d)_))"
                        r"(?:(FE|L\d\d)_)?([0-9A-Fa-f]{5,8})\Z")
ALIGNMENT = 8


def signed(value: int) -> int:
    return (value & 0x7FFF) - (value & 0x8000)


def pair(high: int, low: int) -> int:
    """The address that a HI16 word and a LO16 word build together."""
    return (((high & 0xFFFF) << 16) + signed(low)) & 0xFFFFFFFF


def aligned(value: int) -> int:
    return (value + ALIGNMENT - 1) & -ALIGNMENT


# --------------------------------------------------------------------------
# The two sides
# --------------------------------------------------------------------------

@dataclass
class Section:
    name: str
    type: int
    flags: int
    offset: int
    size: int
    link: int
    info: int


@dataclass
class Symbol:
    name: str
    value: int
    size: int
    type: int
    section: int


@dataclass
class Object:
    data: bytes
    sections: list[Section]
    symbols: list[Symbol]
    relocs: dict[int, list[tuple[int, int, int]]]  # section -> (site, type, symbol) in table order

    def body(self, index: int) -> bytes:
        section = self.sections[index]
        return self.data[section.offset:section.offset + section.size]

    @property
    def text(self) -> int:
        return next((i for i, item in enumerate(self.sections) if item.name == ".text"), -1)


def read_object(data: bytes) -> Object:
    """Read a 32-bit little-endian relocatable ELF."""
    if data[:6] != b"\x7fELF\x01\x01":
        raise ValueError("not a 32-bit little-endian ELF object")
    table = struct.unpack_from("<I", data, 0x20)[0]
    entry, count, names = struct.unpack_from("<HHH", data, 0x2E)
    headers = [struct.unpack_from("<10I", data, table + i * entry) for i in range(count)]

    def string(at: int) -> str:
        return data[at:data.index(b"\0", at)].decode("ascii")

    sections = [Section(string(headers[names][4] + h[0]), h[1], h[2], h[4], h[5], h[6], h[7])
                for h in headers]
    symbols: list[Symbol] = []
    relocs: dict[int, list[tuple[int, int, int]]] = {}
    for section in sections:
        if section.type == SHT_SYMTAB:
            for at in range(section.offset, section.offset + section.size, 16):
                name, value, size, info, _other, where = struct.unpack_from("<IIIBBH", data, at)
                symbols.append(Symbol(string(sections[section.link].offset + name), value, size,
                                      info & 15, where))
        elif section.type == SHT_REL:
            items = relocs.setdefault(section.info, [])
            for at in range(section.offset, section.offset + section.size, 8):
                site, info = struct.unpack_from("<II", data, at)
                items.append((site, info & 0xFF, info >> 8))
        elif section.type == SHT_RELA:
            raise ValueError(f"{section.name}: relocations with addends are not supported")
    return Object(data, sections, symbols, relocs)


@dataclass
class Retail:
    """One SNR2 module; `relocs` maps a site to (is named, type, name, addend)."""
    tag: str
    data: bytes
    end: int
    relocs: dict[int, tuple[bool, int, str, int]]
    exports: dict[str, int]
    packed_at: int = 0

    def word(self, at: int) -> int:
        return WORD.unpack_from(self.data, at)[0]

    @cached_property
    def boundaries(self) -> list[int]:
        return sorted(set(self.exports.values()))

    @cached_property
    def sites(self) -> list[int]:
        return sorted(self.relocs)

    @cached_property
    def pointers(self) -> list[int]:
        """Every address inside the module that one of its relocations refers to."""
        found = {self.exports[name] + addend for named, _type, name, addend in self.relocs.values()
                 if named and name in self.exports}
        for item in iter_packed_relocations(self.data, self.packed_at, self.end):
            if PACKED[item.kind] == R_HI16:
                found.add(pair(self.word(item.site), self.word(item.low_site)))
            elif PACKED[item.kind] == R_32:
                found.add(self.word(item.site))
        return sorted(found)


@lru_cache(maxsize=None)
def read_module(path: Path) -> Retail:
    data = path.read_bytes()
    exports: dict[str, int] = {}
    for item in parse_module(path.name, data).exports:
        exports.setdefault(item.name, item.address)
    relocs = {site: (source == "named", kind if source == "named" else PACKED[kind], name, addend)
              for site, (source, kind, name, addend) in module_tables(data)[0].items()}
    header = HEADER.unpack_from(data)
    return Retail(module_tag(path.name), data, header[1], relocs, exports, header[13])


# --------------------------------------------------------------------------
# The parts of a start-up object
# --------------------------------------------------------------------------

@dataclass
class StaticObject:
    name: str
    section: int
    start: int
    size: int


@dataclass
class Parts:
    unit: Symbol
    behind: list[Symbol]        # the constructors, then _GLOBAL_$I$...
    objects: list[StaticObject]


@dataclass
class Result:
    problems: list[str] = field(default_factory=list)
    notes: list[str] = field(default_factory=list)
    linked: bytes = b""
    object_sha256: str = ""


def is_startup(obj: Object) -> bool:
    """A C++ object whose _GLOBAL_$I$... stands behind another function."""
    return any(item.name.startswith(CALLER) and item.section == obj.text and item.value > 0
               for item in obj.symbols) \
        and any(item.name.startswith("__gnu_compiled_cplusplus") for item in obj.symbols)


def parts_of(obj: Object) -> Parts:
    """Name everything the object holds; raise when it holds anything else."""
    text = obj.body(obj.text)
    functions = sorted((item for item in obj.symbols
                        if item.section == obj.text and item.type == STT_FUNC),
                       key=lambda item: item.value)
    if len(functions) < 2 or functions[0].value or not functions[-1].name.startswith(CALLER):
        raise ValueError("the object is not an initializer and its _GLOBAL_$I$ function")
    for item in functions[1:-1]:
        if not CONSTRUCTOR.match(item.name):
            raise ValueError(f"{item.name}: a further function in a start-up object")
    ends = [item.value for item in functions[1:]] + [len(text)]
    for item, end in zip(functions, ends):
        left = text[item.value + item.size:end]
        if any(left) or item.value + item.size > end or (item is not functions[-1]
                                                         and len(left) >= ALIGNMENT):
            raise ValueError(f"{item.name}: code behind it that is in no function")

    objects: list[StaticObject] = []
    for index, section in enumerate(obj.sections):
        if not section.flags & SHF_ALLOC or not section.size or index == obj.text:
            continue
        if section.name not in DATA_SECTIONS:
            raise ValueError(f"{section.name}: a start-up object holds zero-filled data only")
        if obj.relocs.get(index) or (section.type != SHT_NOBITS and any(obj.body(index))):
            raise ValueError(f"{section.name}: initialized data")
        named = sorted((item.value, item.size, item.name) for item in obj.symbols
                       if item.section == index and item.type != STT_SECTION and item.name)
        at = 0
        limits = [value for value, _size, _name in named[1:]] + [section.size]
        for (value, size, name), limit in zip(named, limits):
            # A file-local object (.lcomm) has no size: it reaches up to the next one.
            size = size or limit - value
            if value - at >= ALIGNMENT or value < at:
                break
            objects.append(StaticObject(name, index, value, size))
            at = value + size
        if not 0 <= section.size - at < ALIGNMENT:
            raise ValueError(f"{section.name}: data that belongs to no object")
    for item in obj.symbols:
        if item.section == SHN_COMMON:
            raise ValueError(f"{item.name}: a common symbol")
    return Parts(functions[0], functions[1:], objects)


# --------------------------------------------------------------------------
# The comparison
# --------------------------------------------------------------------------

class Comparison:
    def __init__(self, obj: Object, retail: Retail, offset: int):
        self.obj, self.retail, self.offset = obj, retail, offset
        self.parts = parts_of(obj)
        self.text = obj.body(obj.text)
        self.relocs = obj.relocs.get(obj.text, [])
        self.problems: list[str] = []
        self.addresses: dict[str, int] = {}

    def word(self, at: int) -> int:
        return WORD.unpack_from(self.text, at)[0]

    def fixed_address(self, name: str) -> int | None:
        """The address a name has in this module, whatever the code says."""
        if name in self.retail.exports:
            return self.retail.exports[name]
        local = LOCAL_NAME.match(name)
        if local and local.group(1) in (None, self.retail.tag):
            return int(local.group(2), 16)
        return None

    def address(self, name: str, found: int) -> int | None:
        """The address of a name; `found` is what the retail site makes of it.

        A local name of another module takes its value from the first site.
        """
        address = self.fixed_address(name)
        if address is None:
            if not LOCAL_NAME.match(name):
                return None
            address = self.addresses.get(name, found)
        return self.addresses.setdefault(name, address)

    def own_reference(self, symbol: Symbol) -> bool:
        return symbol.type == STT_SECTION and any(symbol.section == item.section
                                                  for item in self.parts.objects)

    def own_references(self) -> dict[int, tuple[StaticObject, int, int, int]]:
        """Site -> (object, offset in it, high site, low site) of the file's own data.

        The assembler writes such a reference as section + offset.  At the end
        of an array the offset fits two objects: the array, whose limit a loop
        needs, and the next one.  The retail address decides.
        """
        length = self.parts.unit.size
        body = [item for item in self.relocs if item[0] < length]
        highs = sorted((site, (self.word(site) >> 16) & 31,
                        self.own_reference(self.obj.symbols[symbol]))
                       for site, kind, symbol in body if kind == R_HI16)
        chosen: dict[int, StaticObject] = {}
        found: dict[int, tuple[StaticObject, int, int, int]] = {}
        order = sorted(range(len(body)), key=lambda n: (body[n][1], n))   # high halves first
        for number in order:
            site, kind, index = body[number]
            symbol = self.obj.symbols[index]
            if not self.own_reference(symbol):
                continue
            high: int | None = site
            low: int | None = site
            if kind == R_HI16:
                low = next((item[0] for item in body[number + 1:]
                            if item[1] == R_LO16 and item[2] == index), None)
            elif kind == R_LO16:
                base = (self.word(site) >> 21) & 31
                last = next((item for item in reversed(highs)
                             if item[0] < site and item[1] == base), None)
                high = last[0] if last and last[2] else None
            else:
                low = None
            if low is None:
                self.problems.append(f"+0x{site:X}: unsupported reference to the file's own data")
                continue
            at = pair(self.word(high) if high is not None else 0, self.word(low))
            want = None if high is None else pair(self.retail.word(self.offset + high),
                                                  self.retail.word(self.offset + low))
            item = self.object_at(symbol.section, at, want, chosen.get(high))
            if item is not None and kind == R_HI16:
                chosen[site] = item
            elif item is not None and chosen.get(high) is not item:
                # The base register was loaded again: the last high half of the same object.
                high = max((h for h, held in chosen.items() if h < site and held is item),
                           default=None)
            if item is None or high is None:
                self.problems.append(f"+0x{site:X}: section offset 0x{at:X} is in no object of "
                                     "the file, or its high half is missing")
                continue
            found[site] = (item, at - item.start, high, low)
        # One high half serves one object, and one 64 KiB window of it.
        served: dict[int, tuple[str, int]] = {}
        for site, (item, delta, high, _low) in sorted(found.items()):
            window = (item.name, (delta + 0x8000) >> 16)
            if served.setdefault(high, window) != window:
                self.problems.append(f"+0x{site:X}: the high half at +0x{high:X} serves "
                                     f"{served[high][0]} and {item.name}")
        return found

    def object_at(self, section: int, at: int, want: int | None,
                  held: StaticObject | None) -> StaticObject | None:
        items = [item for item in self.parts.objects if item.section == section]
        fits = [item for item in items if item.start <= at < item.start + item.size] \
            + [item for item in items if item.start + item.size == at]
        if held in fits:
            return held
        if want is not None:
            for item in fits:
                if self.fixed_address(item.name) == want - (at - item.start):
                    return item
        return fits[0] if fits else None

    def initializer(self) -> bytes:
        """Link the initializer; every word and every relocation is the retail one."""
        length = self.parts.unit.size
        linked = bytearray(self.text[:length])
        own = self.own_references()
        body = [item for item in self.relocs if item[0] < length]
        low_of: dict[int, int] = {}
        high_of: dict[int, int] = {}
        last: dict[int, int] = {}
        for number, (site, kind, index) in enumerate(body):
            if kind == R_HI16:
                last[index] = site
                low = next((item[0] for item in body[number + 1:]
                            if item[1] == R_LO16 and item[2] == index), None)
                if low is not None:
                    low_of[site] = low
            elif kind == R_LO16 and index in last:
                high_of[site] = last[index]

        for site, kind, index in body:
            symbol = self.obj.symbols[index]
            where = f"+0x{site:X}"
            if kind not in (R_26, R_HI16, R_LO16):
                self.problems.append(f"{where}: relocation type {kind} in an initializer")
                continue
            if self.own_reference(symbol):
                if site not in own:
                    continue                       # reported already
                item, addend, high, low = own[site]
                name = item.name
            else:
                name, item = symbol.name, None
                high = site if kind == R_HI16 else high_of.get(site)
                low = site if kind == R_LO16 else low_of.get(site)
                if kind != R_26 and (high is None or low is None):
                    self.problems.append(f"{where}: one half of an address without the other")
                    continue
                addend = (self.word(site) & 0x3FFFFFF) << 2 if kind == R_26 \
                    else pair(self.word(high), self.word(low))
            entry = self.retail.relocs.get(self.offset + site)
            if entry is None or entry[1] != kind:
                self.problems.append(f"{where}: {KIND[kind]} {name}, the retail has "
                                     f"{KIND[entry[1]] if entry else 'no relocation'}")
                continue
            named, _kind, retail_name, retail_addend = entry
            here = self.retail.word(self.offset + site)
            target = (here & 0x3FFFFFF) << 2 if kind == R_26 \
                else pair(self.retail.word(self.offset + high),
                          self.retail.word(self.offset + low))
            if symbol.section == self.obj.text:
                address = self.offset + (0 if symbol.type == STT_SECTION else symbol.value)
                if named:
                    address = None
            elif named:
                address = 0 if (item is None and symbol.section == 0 and name == retail_name
                                and signed32(addend) == retail_addend) else None
            elif symbol.section == 0 or item is not None \
                    or any(name == own_item.name for own_item in self.parts.objects):
                address = self.address(name, (target - addend) & 0xFFFFFFFF)
            else:
                address = None
            if address is None:
                self.problems.append(f"{where}: {name}+0x{addend:X} is not what the retail "
                                     f"names here ({retail_name or f'0x{target:X}'})")
                continue
            WORD.pack_into(linked, site, relocated(self.word(site), kind, address + addend))

        sites = {site for site, _kind, _index in body}
        first = bisect.bisect_left(self.retail.sites, self.offset)
        stop = bisect.bisect_left(self.retail.sites, self.offset + length)
        for at in self.retail.sites[first:stop]:
            if at - self.offset not in sites:
                self.problems.append(f"+0x{at - self.offset:X}: the retail has a relocation, "
                                     "the object has none")
        retail = self.retail.data[self.offset:self.offset + length]
        wrong = [at for at in range(0, length, 4) if linked[at:at + 4] != retail[at:at + 4]]
        if wrong:
            self.problems.append(f"{len(wrong)} word(s) of the initializer differ, the first at "
                                 f"+0x{wrong[0]:X}")
        touched = {item.name for item, _addend, _high, _low in own.values()} \
            | {self.obj.symbols[index].name for _site, _kind, index in body}
        for item in self.parts.objects:
            if item.name not in touched:
                self.problems.append(f"{item.name}: an object of the file that the initializer "
                                     "does not touch")
        return bytes(linked)

    def code_behind(self) -> None:
        """The constructors and _GLOBAL_$I$... are the retail functions too.

        The constructors follow the initializer in the retail module.
        _GLOBAL_$I$... stands there or behind further inline functions of the
        retail file: at the one place of the module that calls the initializer.
        """
        caller = self.parts.behind[-1]
        start, end = aligned(self.parts.unit.size), caller.value + caller.size
        behind = {site: (kind, index) for site, kind, index in self.relocs
                  if site >= self.parts.unit.size}
        words: dict[int, int] = {}
        for at in range(start, end, 4):
            word = self.word(at)
            if at in behind:
                kind, index = behind[at]
                symbol = self.obj.symbols[index]
                if kind != R_26 or symbol.section != self.obj.text:
                    self.problems.append(f"+0x{at:X}: the code behind the initializer refers to "
                                         f"{symbol.name or 'data'}")
                    return
                base = self.offset + (0 if symbol.type == STT_SECTION else symbol.value)
                word = relocated(word, kind, base + ((word & 0x3FFFFFF) << 2))
            words[at] = word
        call = 3 << 26 | self.offset >> 2
        calls = [at for at in words if at >= caller.value and words[at] == call and at in behind]
        if len(calls) != 1:
            self.problems.append(f"{caller.name}: does not call the initializer once")
            return
        move = 0
        if not self.is_call(self.offset + calls[0], call):
            places = [at for at in self.retail.sites if self.is_call(at, call)]
            if len(places) != 1:
                self.problems.append(f"{caller.name}: the module calls the initializer at "
                                     f"{len(places)} places")
                return
            move = places[0] - self.offset - calls[0]
        for at, word in words.items():
            place = self.offset + at + (move if at >= caller.value else 0)
            if not 0 <= place <= self.retail.end - 4 or word != self.retail.word(place) \
                    or (at in behind) != (place in self.retail.relocs):
                self.problems.append(f"+0x{at:X}: the code behind the initializer differs from "
                                     f"the retail at 0x{place:X}")
                return

    def is_call(self, at: int, call: int) -> bool:
        entry = self.retail.relocs.get(at)
        return entry is not None and entry[:2] == (False, R_26) and self.retail.word(at) == call

    def data_sizes(self) -> list[str]:
        """Check each object against the retail data around its address."""
        notes: list[str] = []
        placed = sorted((self.addresses[item.name], item.size, item.name)
                        for item in self.parts.objects if item.name in self.addresses)
        for number, (start, size, name) in enumerate(placed):
            end = start + size
            following = placed[number + 1][0] if number + 1 < len(placed) else self.retail.end
            if end > following:
                self.problems.append(f"{name}: {size} bytes run into the next object or out of "
                                     "the module")
                continue
            names = self.retail.boundaries
            at = bisect.bisect_right(names, start)
            if at < len(names) and names[at] < end:
                self.problems.append(f"{name}: {size} bytes run over the retail symbol at "
                                     f"0x{names[at]:X}")
                continue
            site = bisect.bisect_left(self.retail.sites, start - 3)
            if any(self.retail.data[start:end]) or (site < len(self.retail.sites)
                                                    and self.retail.sites[site] < end):
                self.problems.append(f"{name}: the retail data is not zero over {size} bytes")
                continue
            at = bisect.bisect_left(names, end)
            following = min(following, names[at] if at < len(names) else following)
            if following <= aligned(end):
                continue
            first = bisect.bisect_left(self.retail.pointers, end)
            if first == len(self.retail.pointers) or self.retail.pointers[first] >= following:
                self.problems.append(f"{name}: nothing in the module refers to the "
                                     f"{following - end} bytes behind its {size} bytes")
            else:
                notes.append(f"{name}: the module does not confirm its size of {size} bytes; "
                             f"the next known object is {following - end} bytes behind it")
        return notes


def signed32(value: int) -> int:
    return (value & 0x7FFFFFFF) - (value & 0x80000000)


def relocated(word: int, kind: int, target: int) -> int:
    if kind == R_26:
        return (word & 0xFC000000) | ((target >> 2) & 0x3FFFFFF)
    if kind == R_HI16:
        return (word & 0xFFFF0000) | (((target + 0x8000) >> 16) & 0xFFFF)
    return (word & 0xFFFF0000) | (target & 0xFFFF)


def compare(obj: Object, retail: Retail, offset: int, size: int) -> Result:
    """Compare a start-up object with the unit of SIZE bytes at OFFSET."""
    result = Result(object_sha256=hashlib.sha256(obj.data).hexdigest())
    try:
        work = Comparison(obj, retail, offset)
    except ValueError as error:
        result.problems.append(str(error))
        return result
    if work.parts.unit.size != size:
        result.problems.append(f"the initializer is {work.parts.unit.size} bytes, the unit "
                               f"is {size}")
        return result
    # A name with the tag of another module takes its address from the retail
    # code.  Only the module of the unit's own tag confirms it.
    home = LOCAL_NAME.match(work.parts.unit.name)
    for item in work.parts.objects:
        local = LOCAL_NAME.match(item.name)
        if home and local and local.group(1) not in (None, home.group(1)):
            work.problems.append(f"{item.name}: an object with the tag of another module than "
                                 f"{work.parts.unit.name}")
    for symbol in obj.symbols:
        local = LOCAL_NAME.match(symbol.name)
        if symbol.section == 0 and home and local and local.group(1) not in (None, home.group(1)):
            work.problems.append(f"{symbol.name}: a reference with the tag of another module "
                                 f"than {work.parts.unit.name}")
    result.linked = work.initializer()
    work.code_behind()
    result.notes = work.data_sizes()
    result.problems = work.problems
    return result


def misnamed(obj: Object, stem: str) -> str:
    """The problem when the first function of the object is not the unit the file is named after.

    Without `extern "C"` the compiler mangles the name, and a label in the
    source text may be one that the compiler never saw.
    """
    names = [item.name for item in obj.symbols
             if item.section == obj.text and item.type == STT_FUNC and item.value == 0]
    if any(file_stem(name) == stem for name in names):
        return ""
    return f"the object defines {', '.join(names) or 'no function'} and not the unit {stem}"


def measure(module: Path, row: dict[str, str], source: Path,
            profiles: dict[str, dict]) -> Result | None:
    """Compile and compare the C++ source of a placement row.

    None when it is not a start-up object: then the harness measures it.
    Either way the object must define the unit.
    """
    if source.suffix != ".cc":
        return None
    from build import compile_source
    try:
        obj = read_object(compile_source(source, row["source"], row.get("profile") or "",
                                         profiles))
    except (ValueError, OSError) as error:
        return Result([str(error)])
    problem = misnamed(obj, source.stem)
    if problem:
        return Result([problem])
    if not is_startup(obj):
        return None
    return compare(obj, read_module(module), int(row["offset"], 0), int(row["size"]))
