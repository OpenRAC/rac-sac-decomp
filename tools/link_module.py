#!/usr/bin/env python3
"""Link every source of a program at once, and compare the result with the retail.

The body, placement and module gates compare each object alone, at its own
place.  This one gives all the objects of a module (or of the boot executable)
to one linker run:

* each function is one ``.text`` section, in the order of the module.  The
  linker places it behind the function before it; where the module leaves more
  room than the alignment of the section asks for, the script says where the
  next one starts;
* a function name has the address that the linker gives to the source that
  defines it.  Nothing about it is read from the retail module;
* the strings, the constants and the jump tables that the compiler writes into
  ``.rodata`` go to the address where the retail code reads them.  Jump tables
  hold the addresses of the linked code;
* what no source gives comes from the user's own copy of the disc: the original
  assembly routines and the other data.  The words of that data that hold a
  function pointer are relocations against the function, so they follow the
  link as well.  A name of data gets the address that the retail code uses; all
  sources must agree on it, and so must the symbol table of the module when it
  has the name.

The linked image must equal the retail image, byte for byte.  Then the tables
behind the image are checked against the link: the module must hold exactly
the relocations of the linked objects, with the same imported names and
addends, and each name that it exports must have the address of the link.  With
the tables, the whole file must have the pinned SHA-256.  With --image, the disc
image that carries the rebuilt files must have its pinned SHA-256, too.

The objects are those of ``tools/build.py --out``.  The linker is any GNU ld
that knows little-endian MIPS (``mips-linux-gnu-ld``).

With ``--version pal`` the programs are those of the European release.  Their bodies
come from ``tools/carry.py``: the USA sources at their places there, and the sources of
that release's own table, whose objects are in the directory of ``--own-objects``
(``tools/build.py --version pal --out``).

Usage:
  python3 tools/link_module.py --modules <private dir> --objects <dir>
          [--boot <private boot>] [--image <private image>] [--linker <ld>]
          [--only FE.REL,LEVEL1.REL] [--jobs 4] [--work <dir>] [--out <private dir>]
          [--version pal --own-objects <dir>]
"""

from __future__ import annotations

import argparse
import bisect
import csv
import hashlib
import json
import shutil
import struct
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass, field, replace
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import carry  # noqa: E402
import versions  # noqa: E402
from code_intervals import code_end_from_relocations  # noqa: E402
from disc import IsoDisc  # noqa: E402
from level_names import module_order  # noqa: E402
from rel import HEADER, RELOCATION, SYMBOL, iter_packed_relocations, unpack_relocation  # noqa: E402

BODIES = ROOT / "config/levels/bodies.tsv"
MODULES = ROOT / "config/levels/modules.tsv"
BOOT_BODIES = ROOT / "config/boot/bodies.tsv"
ASSEMBLY = ROOT / "config/handwritten_asm.tsv"
TARGET = ROOT / "config/target.json"
BOOT_NAME = "SCUS_976.23"
MODULE_SUFFIX = ".REL"
CODE_START = 0x80
WORD = struct.Struct("<I")
ELF_HEADER = struct.Struct("<16sHHIIIIIHHHHHH")
ELF_SECTION = struct.Struct("<10I")
ELF_SYMBOL = struct.Struct("<IIIBBH")
ELF_RELOCATION = struct.Struct("<II")
R_32, R_26, R_HI16, R_LO16, R_15_S3 = 2, 4, 5, 6, 119
PACKED = {0: R_LO16, 1: R_HI16, 2: R_26, 3: R_32}
STT_FUNC, STT_SECTION = 2, 3
SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_NOBITS, SHT_REL = 1, 2, 3, 8, 9
SHN_ABS, SHN_COMMON = 0xFFF1, 0xFFF2
# Little-endian, 32-bit, MIPS III code of the R5900; every input gets the same flags.
E_FLAGS = 0x20920001


def signed16(value: int) -> int:
    value &= 0xFFFF
    return value - 0x10000 if value & 0x8000 else value


def rows_of(path: Path) -> list[dict[str, str]]:
    with path.open(encoding="utf-8", newline="") as handle:
        return list(csv.DictReader((line for line in handle if not line.startswith("#")),
                                   delimiter="\t"))


# --------------------------------------------------------------------------
# Objects
# --------------------------------------------------------------------------

@dataclass(frozen=True)
class Reloc:
    offset: int
    kind: int
    name: str           # a symbol, or "" for the function itself and its constants
    rodata: bool        # against the read-only data of the object


@dataclass(frozen=True)
class SourceObject:
    """What the link takes of one compiled source."""
    text: bytes
    relocs: tuple[Reloc, ...]
    rodata: bytes
    tables: tuple[tuple[int, int], ...]         # (offset in rodata, offset in the text)
    defines: tuple[tuple[str, int], ...]        # (name, offset in the text)
    statics: tuple[tuple[str, int], ...]        # (name, size) of the zero-filled objects
    loose: int                  # bytes of tables that the code does not use (exception frames)
    align: int                  # alignment of the code


def read_object(data: bytes, size: int) -> SourceObject:
    """The first `size` bytes of the code of one object, with its constants."""
    if data[:6] != b"\x7fELF\x01\x01":
        raise ValueError("not a 32-bit little-endian ELF object")
    fields = ELF_HEADER.unpack_from(data)
    shoff, count, strings = fields[6], fields[12], fields[13]
    sections = [ELF_SECTION.unpack_from(data, shoff + index * ELF_SECTION.size)
                for index in range(count)]

    def text_at(at: int) -> str:
        return data[at:data.index(b"\0", at)].decode("ascii")

    names = [text_at(sections[strings][4] + section[0]) for section in sections]
    index_of = {name: index for index, name in enumerate(names)}
    symtab = next(section for section in sections if section[1] == SHT_SYMTAB)
    strtab = sections[symtab[6]][4]
    symbols = []
    for at in range(symtab[4], symtab[4] + symtab[5], ELF_SYMBOL.size):
        name_at, value, extent, info, _other, section = ELF_SYMBOL.unpack_from(data, at)
        symbols.append((text_at(strtab + name_at), value, info >> 4, info & 15, section, extent))
    code = index_of[".text"]
    constants = index_of.get(".rodata", -1)

    def contents(index: int) -> bytes:
        section = sections[index]
        if section[1] == SHT_NOBITS:
            return bytes(section[5])
        return data[section[4]:section[4] + section[5]]

    def relocations(index: int):
        for section in sections:
            if section[1] == SHT_REL and section[7] == index:
                for at in range(section[4], section[4] + section[5], 8):
                    offset, info = ELF_RELOCATION.unpack_from(data, at)
                    yield offset, info & 0xFF, symbols[info >> 8]

    text = contents(code)
    if len(text) < size:
        raise ValueError("the object has less code than its placements")
    # Only the object of a start-up function has more code: the constructors and the
    # caller that the compiler adds, which are functions of their own in the module.
    if text[size:].strip(b"\0") and not {".data", ".bss"} & set(names):
        raise ValueError("the object has more code than its placements")
    code_relocs = list(relocations(code))
    used = {symbol[4] for _offset, _kind, symbol in code_relocs}
    others = {index_of[name] for name in (".data", ".bss", ".gcc_except_table") if name in index_of}
    # The static objects of a start-up function: zero bytes that it fills.
    zeroed = {index: contents(index) for index in others & used}
    if any(block.strip(b"\0") for block in zeroed.values()):
        raise ValueError("the object has initialized data")
    found = sorted((section, value, extent, name) for name, value, _bind, kind, section, extent
                   in symbols if section in zeroed and name and kind != STT_SECTION)
    # A file-local object has no size of its own: it reaches up to the next one.
    statics = [(section, value, extent or
                (after[1] if after and after[0] == section else sections[section][5]) - value, name)
               for (section, value, extent, name), after in zip(found, [*found[1:], None])]
    if zeroed:
        text, code_relocs = name_statics(text, code_relocs, zeroed, statics)
    relocs = []
    for offset, kind, (name, value, _bind, _type, section, _size) in code_relocs:
        if offset >= size:
            continue
        rodata = section == constants
        if rodata and (name or value):
            raise ValueError("a constant with a symbol of its own")
        if not name and not rodata and (section != code or value):
            raise ValueError(f"a relocation against {names[section]}")
        relocs.append(Reloc(offset, kind, name, rodata))
    rodata = contents(constants) if constants >= 0 else b""
    tables = []
    for offset, kind, (name, value, _bind, _type, section, _size) in (
            relocations(constants) if constants >= 0 else ()):
        if kind != R_32 or section != code:
            raise ValueError("a constant that is not a jump table holds an address")
        tables.append((offset, value + WORD.unpack_from(rodata, offset)[0]))
    defines = tuple((name, value) for name, value, bind, kind, section, _size in symbols
                    if section == code and kind == STT_FUNC and value < size and (bind or not value))
    return SourceObject(text[:size], tuple(relocs), rodata, tuple(sorted(tables)), defines,
                        tuple((name, extent) for _section, _value, extent, name in statics),
                        sum(sections[index][5] for index in others - used), sections[code][8])


def name_statics(text: bytes, relocs: list, data: dict[int, bytes], statics: list) -> tuple:
    """Name the object that each relocation against the data section of a start-up object means.

    The assembler writes these addresses as an offset in the section.  The objects lie
    elsewhere in the module, so each one needs its name back.
    """
    text, out, waiting = bytearray(text), [], []
    starts = [(section, value) for section, value, _extent, _name in statics]

    def named(section: int, offset: int) -> tuple[tuple, int]:
        _section, value, extent, name = statics[bisect.bisect_right(starts, (section, offset)) - 1]
        if _section != section or not value <= offset < value + max(extent, 1):
            raise ValueError("a relocation behind the objects of the file")
        return (name, 0, 1, 1, 0, 0), offset - value

    high = 0
    for offset, kind, symbol in relocs:
        section = symbol[4]
        if section not in data:
            out.append((offset, kind, symbol))
        elif symbol[0]:
            out.append((offset, kind, (symbol[0], 0, 1, 1, 0, 0)))
        elif kind == R_HI16:
            high = WORD.unpack_from(text, offset)[0]
            waiting.append((len(out), offset))
            out.append(None)
        elif kind == R_LO16:
            word = WORD.unpack_from(text, offset)[0]
            target, inside = named(section, ((high & 0xFFFF) << 16) + signed16(word))
            if inside > 0x7FFF:
                raise ValueError("an address too far in an object of the file")
            WORD.pack_into(text, offset, word & 0xFFFF0000 | inside)
            for place, site in waiting:
                WORD.pack_into(text, site, WORD.unpack_from(text, site)[0] & 0xFFFF0000)
                out[place] = site, R_HI16, target
            waiting = []
            out.append((offset, kind, target))
        else:
            raise ValueError(f"a relocation of kind {kind} against the data of the file")
    if waiting:
        raise ValueError("a HI16 without a LO16")
    return bytes(text), out


def write_object(sections: list[tuple[str, int, bytes, list[tuple[int, int, str]]]],
                 defined: list[tuple[str, int, int]]) -> bytes:
    """A relocatable object.

    A section is (name, alignment, contents, relocations), a relocation (offset, kind,
    symbol), a defined symbol (name, section number from 0 or -1 for an address, value).
    """
    numbers = {name: number for number, (name, _section, _value) in enumerate(defined, 1)}
    used = [name for *_rest, relocs in sections for _offset, _kind, name in relocs]
    undefined = [name for name in dict.fromkeys(used) if name not in numbers]
    for name in undefined:
        numbers[name] = len(numbers) + 1
    names = bytearray(b"\0")
    table = bytearray(ELF_SYMBOL.size)
    for name, section, value in [*defined, *((name, None, 0) for name in undefined)]:
        index = 0 if section is None else SHN_ABS if section < 0 else section + 1
        table += ELF_SYMBOL.pack(len(names), value, 0, 0x10, 0, index)
        names += name.encode("ascii") + b"\0"
    headers, body, titles = [ELF_SECTION.pack(*[0] * 10)], bytearray(), bytearray(b"\0")

    def add(name: str, kind: int, flags: int, contents: bytes, link: int = 0, info: int = 0,
            align: int = 4, entry: int = 0) -> None:
        body.extend(bytes(-len(body) % 16))
        headers.append(ELF_SECTION.pack(len(titles), kind, flags, 0, ELF_HEADER.size + len(body),
                                        len(contents), link, info, align, entry))
        titles.extend(name.encode("ascii") + b"\0")
        body.extend(contents)

    relocated = [(number, relocs) for number, (*_rest, relocs) in enumerate(sections, 1) if relocs]
    symtab = len(sections) + len(relocated) + 1
    for name, align, contents, _relocs in sections:
        add(name, SHT_PROGBITS, 7, contents, align=align)
    for number, relocs in relocated:
        packed = b"".join(ELF_RELOCATION.pack(offset, numbers[name] << 8 | kind)
                          for offset, kind, name in relocs)
        add(".rel" + sections[number - 1][0], SHT_REL, 0, packed, symtab, number, entry=8)
    add(".symtab", SHT_SYMTAB, 0, bytes(table), symtab + 1, 1, entry=ELF_SYMBOL.size)
    add(".strtab", SHT_STRTAB, 0, bytes(names), align=1)
    titles_at = len(titles)
    add(".shstrtab", SHT_STRTAB, 0, bytes(titles) + b".shstrtab\0", align=1)
    assert titles_at + 10 == len(titles)
    body.extend(bytes(-len(body) % 4))
    head = ELF_HEADER.pack(b"\x7fELF\x01\x01\x01" + bytes(9), 1, 8, 1, 0, 0,
                           ELF_HEADER.size + len(body), E_FLAGS, ELF_HEADER.size, 0, 0,
                           ELF_SECTION.size, len(headers), symtab + 2)
    return head + bytes(body) + b"".join(headers)


# --------------------------------------------------------------------------
# The retail program
# --------------------------------------------------------------------------

@dataclass
class Retail:
    name: str
    data: bytes                                 # the image, from address `base` on
    base: int
    code: tuple[int, int]
    whole: bytes
    image_at: int                               # where the image starts in the file
    named: dict[int, tuple[str, int, int]] = field(default_factory=dict)
    packed: dict[int, int] = field(default_factory=dict)
    exports: dict[str, int] = field(default_factory=dict)

    @property
    def end(self) -> int:
        return self.base + len(self.data)

    def word(self, address: int) -> int:
        return WORD.unpack_from(self.data, address - self.base)[0]

    def bytes_at(self, start: int, end: int) -> bytes:
        return self.data[start - self.base:end - self.base]

    def pattern(self, start: int, end: int) -> bytes:
        """The code of an interval without the fields that hold an address."""
        block = bytearray(self.bytes_at(start, end))
        for at in range(start, end - 3, 4):
            kind = self.packed.get(at) or self.named.get(at, ("", 0, 0))[1]
            if kind:
                keep = 0xFC000000 if kind == R_26 else 0 if kind == R_32 else 0xFFFF0000
                WORD.pack_into(block, at - start, WORD.unpack_from(block, at - start)[0] & keep)
        return bytes(block)


def read_module(name: str, whole: bytes) -> Retail:
    """The image of a module (its names start behind it) and its tables."""
    head = HEADER.unpack_from(whole)
    reloc_at, reloc_count, symbol_at, symbol_count, packed_at = head[1], head[2], head[3], head[4], head[13]
    symbols = [SYMBOL.unpack_from(whole, symbol_at + index * SYMBOL.size)
               for index in range(symbol_count)]
    names = [whole[row[0]:whole.index(b"\0", row[0])].decode("ascii") for row in symbols]
    end = min(row[0] for row in symbols)
    named = {}
    for index in range(reloc_count):
        site, kind, symbol, addend = unpack_relocation(whole, reloc_at + index * RELOCATION.size)
        named[site] = (names[symbol], kind, addend)
    return Retail(name, whole[:end], 0, (CODE_START, code_end_from_relocations(whole)), whole, 0,
                  named, {row.site: PACKED[row.kind]
                          for row in iter_packed_relocations(whole, packed_at, reloc_at)},
                  {text: row[1] for text, row in zip(names, symbols) if row[1]})


def read_boot(name: str, whole: bytes, code: tuple[int, int]) -> Retail:
    """The loaded part of the boot executable; it has no relocations left."""
    fields = ELF_HEADER.unpack_from(whole)
    phoff, count = fields[5], fields[10]
    loads = [struct.unpack_from("<8I", whole, phoff + index * 32) for index in range(count)]
    kind, offset, address, _physical, filesz, *_rest = next(
        load for load in loads if load[0] == 1 and load[2] <= code[0] < load[2] + load[4])
    return Retail(name, whole[offset:offset + filesz], address, code, whole, offset)


def unknown_code(retail: Retail, start: int, end: int, routines: dict[int, set[bytes]]) -> int | None:
    """The first address of an interval that is neither zero nor a recorded assembly routine.

    `routines` holds the patterns of config/handwritten_asm.tsv by size.  One row stands for
    the routine in every module, so it is found by its code.
    """
    at = start
    while at < end:
        if not retail.word(at):
            at += 4
            continue
        size = next((size for size, patterns in routines.items()
                     if at + size <= end and retail.pattern(at, at + size) in patterns), 0)
        if not size:
            return at
        at += size
    return None


# --------------------------------------------------------------------------
# The plan of one link
# --------------------------------------------------------------------------

@dataclass
class Plan:
    """The inputs of one linker run."""
    retail: Retail
    placed: list[tuple[int, SourceObject]]
    problems: list[str] = field(default_factory=list)
    defines: dict[str, int] = field(default_factory=dict)
    measured: dict[str, int] = field(default_factory=dict)
    imports: list[tuple[int, int, str, int]] = field(default_factory=list)
    fixed: dict[int, str] = field(default_factory=dict)     # sites without a relocation
    constants: dict[int, tuple[bytes, list[tuple[int, int, int]]]] = field(default_factory=dict)
    unread: int = 0             # bytes of data that no code reads: their place is unknown
    texts: list[tuple[int, bytes, list[tuple[int, int, str]]]] = field(default_factory=list)

    def problem(self, text: str) -> None:
        self.problems.append(f"{self.retail.name}: {text}")

    def pairs(self, at: int, source: SourceObject):
        """(relocation, our addend, the value the retail code has there) of each address.

        The assembler writes a HI16 before the LO16 of the same symbol; a LO16 without
        one of its own uses the last.  A HI16 comes back with the LO16 behind it.
        """
        waiting: dict[tuple[str, bool], list[Reloc]] = defaultdict(list)
        last: dict[tuple[str, bool], int] = {}
        for reloc in source.relocs:
            key = reloc.name, reloc.rodata
            ours = WORD.unpack_from(source.text, reloc.offset)[0]
            if reloc.kind == R_26:
                retail = self.retail.word(at + reloc.offset)
                yield reloc, (ours & 0x3FFFFFF) << 2, (retail & 0x3FFFFFF) << 2
            elif reloc.kind == R_HI16:
                waiting[key].append(reloc)
                last[key] = reloc.offset
            elif reloc.kind == R_LO16:
                high = last.get(key)
                if high is None:
                    self.problem(f"0x{at + reloc.offset:X}: a LO16 without a HI16")
                    continue
                for site in waiting.pop(key, []):
                    yield site, *self.pair(at, source, site.offset, reloc.offset)
                yield reloc, *self.pair(at, source, high, reloc.offset)
            elif reloc.kind == R_15_S3:             # the start of a VU0 program
                yield reloc, *((word >> 6 & 0x7FFF) << 3
                               for word in (ours, self.retail.word(at + reloc.offset)))
            elif reloc.kind == R_32:
                yield reloc, ours, self.retail.word(at + reloc.offset)
            else:
                self.problem(f"0x{at + reloc.offset:X}: a relocation of kind {reloc.kind}")
        for rest in waiting.values():
            self.problem(f"0x{at + rest[0].offset:X}: a HI16 without a LO16")

    def pair(self, at: int, source: SourceObject, high: int, low: int) -> tuple[int, int]:
        ours = [WORD.unpack_from(source.text, site)[0] for site in (high, low)]
        retail = [self.retail.word(at + site) for site in (high, low)]
        return tuple(((words[0] & 0xFFFF) << 16) + signed16(words[1])
                     for words in (ours, retail))

    def build(self) -> None:
        for at, source in self.placed:
            for name, value in source.defines:
                if self.defines.setdefault(name, at + value) != at + value:
                    self.problem(f"{name}: defined at 0x{self.defines[name]:X} and at "
                                 f"0x{at + value:X}")
        seen: dict[str, set[int]] = defaultdict(set)
        blocks: list[tuple[int, bytes, list[tuple[int, int, int]]]] = []
        for at, source in self.placed:
            text, relocs, where = bytearray(source.text), [], {}
            for reloc, addend, value in self.pairs(at, source):
                site = at + reloc.offset
                if reloc.rodata:
                    if where.setdefault(addend, value) != value:
                        self.problem(f"0x{site:X}: one constant at two places")
                    # The linker adds the address of this very constant.
                    word = WORD.unpack_from(text, reloc.offset)[0]
                    WORD.pack_into(text, reloc.offset, word & 0xFFFF0000)
                    relocs.append((reloc.offset, reloc.kind, f"constant_{value:08X}"))
                elif not reloc.name:
                    relocs.append((reloc.offset, reloc.kind, self.owner(at, source)))
                elif site in self.retail.named:
                    self.imports.append((site, reloc.kind, reloc.name, addend))
                else:
                    if reloc.name not in self.defines:
                        seen[reloc.name].add(value - addend)
                        if self.retail.packed and site not in self.retail.packed:
                            self.fixed[site] = reloc.name
                    relocs.append((reloc.offset, reloc.kind, reloc.name))
            self.texts.append((at, bytes(text), relocs))
            blocks += self.blocks(at, source, where)
        for name, values in sorted(seen.items()):
            if len(values) > 1:
                self.problem(f"{name}: at " + ", ".join(f"0x{value:X}" for value in sorted(values)))
            self.measured[name] = min(values)
        blocks += [(self.measured[name], bytes(extent), [])
                   for _at, source in self.placed for name, extent in source.statics
                   if name in self.measured]
        self.place_constants(blocks)

    def owner(self, at: int, source: SourceObject) -> str:
        return next(name for name, value in source.defines if value == 0)

    def blocks(self, at: int, source: SourceObject, where: dict[int, int]):
        """The runs of constants of one object, each at the address the code reads."""
        starts: list[tuple[int, int]] = []
        for offset, address in sorted(where.items()):
            if not starts or address - offset != starts[-1][1] - starts[-1][0]:
                starts.append((offset, address))
        self.unread += source.loose + (starts[0][0] if starts else len(source.rodata))
        for (offset, address), following in zip(starts, [*starts[1:], (len(source.rodata), 0)]):
            block = source.rodata[offset:following[0]]
            tables = [(site - offset, at, target) for site, target in source.tables
                      if offset <= site < following[0]]
            # Zero bytes at the end may be the alignment of the next constant: a string
            # keeps one, the rest is not claimed for the source.
            keep = max(len(block.rstrip(b"\0")) + 1, tables[-1][0] + 4 if tables else 0)
            yield address, block[:min(keep, len(block))], tables

    def place_constants(self, blocks) -> None:
        """Keep each constant once: the objects of one file share theirs."""
        start = end = 0
        for address, block, tables in sorted(blocks, key=lambda item: (item[0], -len(item[1]))):
            if address < end:
                held, held_tables = self.constants[start]
                common = min(len(block), len(held) - (address - start))
                if held[address - start:address - start + common] != block[:common]:
                    self.problem(f"0x{address:X}: two sources have other constants there")
                if tables and address != start:
                    self.problem(f"0x{address:X}: a jump table inside another constant")
                if common == len(block):
                    continue
                if tables or held_tables:
                    self.problem(f"0x{address:X}: a jump table over the end of a constant")
                address, block = address + common, block[common:]
            self.constants[address] = (block, tables)
            start, end = address, address + len(block)


def gaps(claimed: list[tuple[int, int]], start: int, end: int) -> list[tuple[int, int]]:
    out, at = [], start
    for left, right in sorted(claimed):
        if left > at:
            out.append((at, min(left, end)))
        at = max(at, right)
    if at < end:
        out.append((at, end))
    return [(left, right) for left, right in out if left < right]


@dataclass
class Link:
    script: str
    objects: dict[str, bytes]
    counts: Counter


def prepare(plan: Plan, routines: dict[int, set[bytes]]) -> Link:
    """The input files and the script of one linker run."""
    retail, counts, objects = plan.retail, Counter(), {}
    items: list[tuple[int, int, int, str]] = []         # address, size, alignment, input
    starts = sorted((at, source) for at, source in plan.placed)
    addresses = [at for at, _source in starts]
    names = {at: plan.owner(at, source) for at, source in starts}

    def symbol_at(address: int) -> tuple[str, int]:
        """The function that holds an address, and the offset in it."""
        index = bisect.bisect_right(addresses, address) - 1
        if index >= 0 and address < addresses[index] + len(starts[index][1].text):
            return names[addresses[index]], address - addresses[index]
        return "", address

    for number, (at, text, relocs) in enumerate(plan.texts):
        name = f"f{number}.o"
        align = starts[number][1].align
        objects[name] = write_object([(".text", align, text, relocs)],
                                     [(symbol, 0, value) for symbol, value in starts[number][1].defines]
                                     if starts[number][0] == at else [])
        items.append((at, len(text), align, f"{name}(.text)"))
        counts["source code"] += len(text)
    sections, defined = [], []
    for address, (block, tables) in sorted(plan.constants.items()):
        data, relocs = bytearray(block), []
        for site, at, target in tables:
            WORD.pack_into(data, site, target)
            relocs.append((site, R_32, names[at]))
        items.append((address, len(block), 1, f"constants.o(.c{address:08x})"))
        sections.append((f".c{address:08x}", 1, bytes(data), relocs))
        counts["source constants"] += len(block)
        counts["source jump table entries"] += len(tables)
    blocks = sorted(plan.constants)
    for name in sorted({name for _at, _text, relocs in plan.texts for _offset, _kind, name in relocs
                        if name.startswith("constant_")}):
        value = int(name.removeprefix("constant_"), 16)
        index = bisect.bisect_right(blocks, value) - 1
        defined.append((name, index, value - blocks[index]))
    constants = sections

    code_start, code_end = retail.code
    claimed = [(at, at + size) for at, size, _align, _name in items]
    sections = []
    for left, right in gaps(claimed, retail.base, retail.end):
        parts = [(left, right)]
        if left < code_end and right > code_start:
            parts = [(left, min(right, code_start)), (max(left, code_start), min(right, code_end)),
                     (max(left, code_end), right)]
        for left, right in parts:
            if left >= right:
                continue
            block = retail.bytes_at(left, right)
            if code_start <= left < code_end:
                unknown = unknown_code(retail, left, right, routines)
                if unknown is not None:
                    plan.problem(f"0x{unknown:X}: code without a source, and no recorded "
                                 "assembly routine")
                kept = len(block) - len(block.lstrip(b"\0"))
                left, block = left + kept // 4 * 4, block[kept // 4 * 4:]
                rest = len(block.rstrip(b"\0"))
                counts["zero bytes between functions"] += right - left - len(block) + kept // 4 * 4
                counts["zero bytes between functions"] += len(block) - (rest + 3) // 4 * 4
                block = block[:(rest + 3) // 4 * 4]
                counts["original assembly"] += len(block)
            elif left < code_start:
                counts["header"] += len(block)
            else:
                counts["disc data"] += len(block)
            if not block:
                continue
            data, relocs = bytearray(block), []
            for site in range(left + -left % 4, left + len(block) - 3, 4):
                if retail.packed.get(site) != R_32:
                    continue
                name, offset = symbol_at(retail.word(site))
                if name:
                    WORD.pack_into(data, site - left, offset)
                    relocs.append((site - left, R_32, name))
                    counts["function pointers in the data"] += 1
            items.append((left, len(block), 1, f"disc.o(.d{left:08x})"))
            sections.append((f".d{left:08x}", 1, bytes(data), relocs))
    # The names that no source defines.  In the data and in the original assembly a name is a
    # symbol of its block; in a source it follows the function that holds it.
    blocks = sorted([(address, address + len(block), "constants.o", number) for number, (address, (
        block, _tables)) in enumerate(sorted(plan.constants.items()))]
        + [(int(name[2:], 16), int(name[2:], 16) + len(block), "disc.o", number)
           for number, (name, _align, block, _relocs) in enumerate(sections)])
    lefts = [block[0] for block in blocks]
    aliases, extra = [], {"constants.o": [], "disc.o": []}
    fixed = set(plan.fixed.values())
    for name, address in sorted(plan.measured.items()):
        owner, offset = symbol_at(address)
        index = bisect.bisect_right(lefts, address) - 1
        if name in fixed:
            extra["disc.o"].append((name, -1, address))
            counts["bounds of the sections, given as numbers"] += 1
        elif owner:
            aliases.append((name, owner, offset))
            counts["other names of a function" if not offset
                   else "names of a further function of a source"] += 1
        elif index >= 0 and address < blocks[index][1]:
            left, _right, where, number = blocks[index]
            extra[where].append((name, number, address - left))
            counts["names of an original assembly routine" if code_start <= address < code_end
                   else "names of data"] += 1
        else:
            extra["disc.o"].append((name, -1, address))
            counts["names of memory outside the image"] += 1
    counts["source data that no code reads (not placed)"] = plan.unread
    counts["names of functions"] = len(plan.defines)
    for text, known in (("functions", plan.defines), ("data", plan.measured)):
        counts[f"names of {text} that the symbol table confirms"] = sum(
            name in known for name in retail.exports)
    objects["constants.o"] = write_object(constants, defined + extra["constants.o"])
    objects["disc.o"] = write_object(sections, extra["disc.o"])

    lines, at = [f"SECTIONS {{ .image 0x{retail.base:X} : {{"], retail.base
    for address, size, align, name in sorted(items):
        if at + -at % align != address:
            lines.append(f". = 0x{address - retail.base:X};")
            counts["starts given by the script"] += name.endswith("(.text)")
        lines.append(name)
        at = address + size
    lines.append("} }")
    lines += [f'"{name}" = "{owner}" + {offset};' for name, owner, offset in aliases]
    inputs = "INPUT(" + " ".join(objects) + ")"
    return Link("\n".join([inputs, *lines, ""]), objects, counts)


def linked_image(data: bytes, base: int) -> bytes:
    """The contents of the one output section."""
    fields = ELF_HEADER.unpack_from(data)
    shoff, count, strings = fields[6], fields[12], fields[13]
    sections = [ELF_SECTION.unpack_from(data, shoff + index * ELF_SECTION.size)
                for index in range(count)]
    titles = sections[strings][4]
    for section in sections:
        at = titles + section[0]
        if data[at:data.index(b"\0", at)] == b".image" and section[3] == base:
            return data[section[4]:section[4] + section[5]]
    raise ValueError("the linked file has no image")


def differences(ours: bytes, retail: bytes, base: int) -> list[int]:
    if len(ours) != len(retail):
        return [base + min(len(ours), len(retail))]
    return [base + at for at in range(0, len(retail), 4) if ours[at:at + 4] != retail[at:at + 4]]


def check_tables(plan: Plan) -> list[str]:
    """The tables behind the image of a module against the relocations of the link."""
    retail, problems = plan.retail, []
    covered = [(at, at + len(source.text)) for at, source in plan.placed]
    starts = [left for left, _right in covered]

    def ours(site: int) -> bool:
        index = bisect.bisect_right(starts, site) - 1
        return index >= 0 and site < covered[index][1]

    # The bounds of the sections are numbers of the original linker: the loader does not
    # touch them, so a name is one everywhere or nowhere.
    fixed = set(plan.fixed.values())
    local = {(at + offset, kind) for at, _text, relocs in plan.texts
             for offset, kind, name in relocs if name not in fixed}
    mixed = {name for at, _text, relocs in plan.texts for offset, _kind, name in relocs
             if name in fixed and at + offset not in plan.fixed}
    problems += [f"{retail.name}: {name} has a relocation at some places only"
                 for name in sorted(mixed)]
    expected = {(site, kind) for site, kind in retail.packed.items() if ours(site)}
    for text, sites in (("missing", expected - local), ("not in the module", local - expected)):
        if sites:
            problems.append(f"{retail.name}: {len(sites)} relocations {text}: "
                            + ", ".join(f"0x{site:X}" for site, _kind in sorted(sites)[:4]))
    # A LO16 only uses the low half of its addend; in some records the high half is that
    # of another symbol, which the loader ignores.
    def used(kind: int, addend: int) -> int:
        return signed16(addend) if kind == R_LO16 else addend

    imports = {(site, kind, name, used(kind, addend)) for site, kind, name, addend in plan.imports}
    wanted = {(site, kind, name, used(kind, addend))
              for site, (name, kind, addend) in retail.named.items() if ours(site)}
    if imports != wanted:
        sites = sorted({row[0] for row in imports ^ wanted})
        problems.append(f"{retail.name}: {len(sites)} imports differ: "
                        + ", ".join(f"0x{site:X}" for site in sites[:4]))
    tables = {address + site for address, (_block, rows) in plan.constants.items()
              for site, _at, _target in rows}
    lost = [site for site in tables if retail.packed.get(site) != R_32]
    if lost:
        problems.append(f"{retail.name}: {len(lost)} jump table entries are no pointers")
    defined = set(starts)
    for name, address in retail.exports.items():
        known = plan.defines.get(name, plan.measured.get(name))
        if known is None and address in defined:
            problems.append(f"{retail.name}: no source names the function {name} at 0x{address:X}")
        elif known is not None and known != address:
            problems.append(f"{retail.name}: {name} is exported at 0x{address:X}")
    return problems


# --------------------------------------------------------------------------
# One program
# --------------------------------------------------------------------------

@lru_cache(maxsize=None)
def cached_object(path: str, size: int) -> SourceObject:
    return read_object(Path(path).read_bytes(), size)


def renamed(source: SourceObject, names: dict[str, str]) -> SourceObject:
    """The object with the names that a release gives to the functions it defines."""
    if not any(name in names for name, _value in source.defines):
        return source
    return replace(source, defines=tuple((names.get(name, name), value)
                                         for name, value in source.defines))


def link_program(retail: Retail, rows: list[dict[str, str]], routines: dict[int, set[bytes]],
                 objects: Path, linker: str, work: Path, out: Path | None = None,
                 names: dict[str, str] | None = None) -> tuple[Counter, list[str], str]:
    """(bytes by origin, problems, SHA-256 and SHA-1 of the rebuilt file) of one linker run.

    A row may name its own directory of objects; `names` holds the functions that the
    release names otherwise than the source.
    """
    placed, problems = [], []
    for row in sorted(rows, key=lambda item: int(item["offset"], 0)):
        path = Path(row.get("objects") or objects) / (Path(row["source"]).stem + ".o")
        try:
            placed.append((int(row["offset"], 0),
                           renamed(cached_object(str(path), int(row["size"])), names or {})))
        except (OSError, ValueError, StopIteration) as error:
            problems.append(f"{retail.name}: {row['source']}: {error}")
    plan = Plan(retail, placed, problems)
    plan.build()
    link = prepare(plan, routines)
    if plan.problems:
        return link.counts, plan.problems, ""
    folder = Path(tempfile.mkdtemp(prefix=retail.name + ".", dir=work))
    try:
        for name, data in link.objects.items():
            (folder / name).write_bytes(data)
        (folder / "module.ld").write_text(link.script, encoding="ascii", newline="\n")
        command = [linker, "-m", "elf32ltsmip", "-e", "0", "-T", "module.ld", "-o", "module.elf"]
        result = subprocess.run(command, cwd=folder, capture_output=True, text=True, check=False)
        messages = [line for line in (result.stderr + result.stdout).splitlines()
                    if line and "RWX permissions" not in line and "NOTE" not in line]
        if result.returncode or not (folder / "module.elf").is_file():
            return link.counts, [f"{retail.name}: the linker stops: " + " | ".join(messages[:6])], ""
        problems = [f"{retail.name}: the linker says: {line}" for line in messages[:6]]
        image = linked_image((folder / "module.elf").read_bytes(), retail.base)
    finally:
        shutil.rmtree(folder, ignore_errors=True)
    wrong = differences(image, retail.data, retail.base)
    if wrong:
        problems.append(f"{retail.name}: {len(wrong)} words differ from the retail: "
                        + ", ".join(f"0x{at:X}" for at in wrong[:8]))
    if retail.packed:
        problems += check_tables(plan)
    whole = (retail.whole[:retail.image_at] + image
             + retail.whole[retail.image_at + len(retail.data):])
    if out is not None and not problems:
        out.mkdir(parents=True, exist_ok=True)
        (out / retail.name).write_bytes(whole)
    return (link.counts, problems,
            f"{hashlib.sha256(whole).hexdigest()} {hashlib.sha1(whole).hexdigest()}")


def read_program(name: str, path: Path, boot_code: tuple[int, int] = (0, 0)) -> Retail:
    whole = path.read_bytes()
    return read_module(name, whole) if name.endswith(MODULE_SUFFIX) else read_boot(name, whole, boot_code)


def run_one(name: str, path: Path, rows: list[dict[str, str]], routines: dict[int, set[bytes]],
            options: dict):
    retail = read_program(name, path, options["boot_code"])
    return name, *link_program(retail, rows, routines, options["objects"], options["linker"],
                               options["work"], options["out"], options["names"].get(name))


def assembly_routines(programs: dict[str, Path], boot_code: tuple[int, int],
                      table: Path = ASSEMBLY, boot_name: str = BOOT_NAME):
    """The patterns of the recorded assembly routines: those of the modules, those of the boot."""
    scopes: dict[str, list[dict[str, str]]] = defaultdict(list)
    for row in rows_of(table):
        scopes[boot_name if row["scope"] == "boot" else row["scope"]].append(row)
    level: dict[int, set[bytes]] = defaultdict(set)
    boot: dict[int, set[bytes]] = defaultdict(set)
    for scope, rows in scopes.items():
        if scope not in programs:
            continue
        retail = read_program(scope, programs[scope], boot_code)
        for row in rows:
            start, size = int(row["start"], 0), int(row["bytes"])
            (boot if scope == boot_name else level)[size].add(retail.pattern(start, start + size))
    # The longest first: no routine is taken for the start of another one.
    return ({size: level[size] for size in sorted(level, reverse=True)},
            {size: boot[size] for size in sorted(boot, reverse=True)})


def disc_hash(image: Path, files: dict[str, bytes]) -> str:
    """SHA-256 of the disc image with the files written over their extents."""
    parts = []
    with IsoDisc(image) as disc:
        for name, data in files.items():
            entry = disc.find(f"BIN/{name}" if name.endswith(MODULE_SUFFIX) else name)
            if entry.size != len(data):
                raise ValueError(f"{name}: not the size of the disc")
            parts.append((entry.extent * 2048, data))
    digest, at = hashlib.sha256(), 0
    with image.open("rb") as handle:
        for start, data in [*sorted(parts), (image.stat().st_size, b"")]:
            while at < start:
                chunk = handle.read(min(1 << 22, start - at))
                if not chunk:
                    raise ValueError("the disc image is too short")
                digest.update(chunk)
                at += len(chunk)
            digest.update(data)
            at += len(data)
            handle.seek(at)
    return digest.hexdigest()


@dataclass
class Release:
    """What the gate reads about one release."""
    boot_name: str
    levels: dict[str, list[dict[str, str]]]
    boot: list[dict[str, str]]
    pinned: dict[str, str]                      # SHA-256, or SHA-1 where the table has that
    iso_sha256: str
    assembly: Path
    names: dict[str, dict[str, str]]            # module -> name in the source -> name there


def usa_release() -> Release:
    levels: dict[str, list[dict[str, str]]] = defaultdict(list)
    for row in rows_of(BODIES):
        levels[row["module"]].append(row)
    target = json.loads(TARGET.read_text(encoding="utf-8"))
    pinned = {row["path"].rsplit("/", 1)[-1]: row["sha256"] for row in rows_of(MODULES)}
    pinned[BOOT_NAME] = target["boot_sha256"]
    return Release(BOOT_NAME, levels, rows_of(BOOT_BODIES), pinned, target["iso_sha256"],
                   ASSEMBLY, {})


def other_release(version: versions.Version, own_objects: Path) -> Release:
    """The bodies of another release: USA sources at their places there, and its own sources."""
    def rows(boot: bool) -> dict[str, list[dict[str, str]]]:
        own = carry.own_sources(version, boot)
        return {name: [{"offset": str(at), "size": str(size), "source": source,
                        "objects": str(own_objects) if source in own else ""}
                       for at, size, source, _usa in found]
                for name, found in carry.bodies(version, boot).items()}

    names: dict[str, dict[str, str]] = defaultdict(dict)
    for row in rows_of(version.config / "levels/symbols.tsv"):
        names[row["module"]][row["usa_symbol"]] = row["symbol"]
    pinned = {program.rsplit("/", 1)[-1]: sha1 for program, section, *_rest, sha1
              in versions.read_programs(version) if section == "-"}
    pinned[version.exe] = pinned.pop("boot")
    return Release(version.exe, rows(False), rows(True)[version.exe], pinned, version.iso_sha256,
                   version.config / "handwritten_asm.tsv", names)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--modules", type=Path, required=True)
    parser.add_argument("--objects", type=Path, required=True,
                        help="the directory that tools/build.py --out wrote")
    parser.add_argument("--boot", type=Path, default=None)
    parser.add_argument("--image", type=Path, default=None,
                        help="put the rebuilt files on this disc image (read only) and hash it")
    parser.add_argument("--linker", default="mips-linux-gnu-ld")
    parser.add_argument("--only", default="", help="names of the programs to link")
    parser.add_argument("--jobs", type=int, default=2)
    parser.add_argument("--work", type=Path, default=None)
    parser.add_argument("--out", type=Path, default=None,
                        help="private directory for the rebuilt files")
    parser.add_argument("--version", default=None, help="the release to link (default: USA)")
    parser.add_argument("--own-objects", type=Path, default=None,
                        help="the objects of that release's own table")
    args = parser.parse_args(argv)
    if args.image is not None and args.out is None:
        parser.error("--image needs --out")
    version = versions.get(args.version)
    if not version.primary and args.own_objects is None:
        parser.error(f"--version {version.key} needs --own-objects")

    release = usa_release() if version.primary else other_release(version, args.own_objects)
    by_module, boot_name, pinned = release.levels, release.boot_name, release.pinned
    jobs = [(name, args.modules / name) for name in sorted(by_module, key=module_order)]
    options = {"objects": args.objects, "linker": args.linker, "out": args.out,
               "work": args.work or Path(tempfile.gettempdir()), "boot_code": (0, 0),
               "names": release.names}
    if args.boot is not None:
        from boot_inventory import inventory                    # noqa: PLC0415

        rows = release.boot
        found = inventory(args.boot, [(int(row["offset"], 0), int(row["size"])) for row in rows])
        by_module[boot_name] = rows
        options["boot_code"] = (found["base"], found["base"] + len(found["text"]))
        jobs.append((boot_name, args.boot))
    level_routines, boot_routines = assembly_routines(dict(jobs), options["boot_code"],
                                                      release.assembly, boot_name)
    only = set(filter(None, args.only.split(",")))
    jobs = [job for job in jobs if not only or job[0] in only]
    total, problems = Counter(), []
    with ProcessPoolExecutor(args.jobs) as pool:
        futures = [pool.submit(run_one, name, path, by_module[name],
                               boot_routines if name == boot_name else level_routines, options)
                   for name, path in jobs]
        for future in futures:
            name, counts, found_problems, digest = future.result()
            same = pinned[name] in digest.split() and not found_problems
            total += counts
            problems += found_problems
            print(f"{name:12s} {len(by_module[name]):6d} functions linked  "
                  f"{'IDENTICAL, the pinned hash' if same else 'NOT IDENTICAL'}", flush=True)
            if not same and not found_problems:
                problems.append(f"{name}: not the pinned hash")
    if args.image is not None and not problems:
        rebuilt = {name: (options["out"] / name).read_bytes() for name, _path in jobs}
        same = disc_hash(args.image, rebuilt) == release.iso_sha256
        print(f"disc image with {len(rebuilt)} rebuilt files  "
              f"{'IDENTICAL, the pinned hash' if same else 'NOT IDENTICAL'}")
        if not same:
            problems.append("the disc image has not the pinned hash")
    for name, count in sorted(total.items()):
        print(f"  {count:12,d} {name}")
    for problem in problems[:60]:
        print(problem)
    print(f"{len(jobs)} programs, {len(problems)} problems")
    return 1 if problems else 0


if __name__ == "__main__":
    raise SystemExit(main())
