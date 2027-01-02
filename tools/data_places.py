#!/usr/bin/env python3
"""Locate the initialised data of every program, and give each object one label.

Each program is planned as tools/link_module.py links it: that gives the address of every
name of data that an accepted source uses, and the place of every constant and switch table
that a source holds.  With the symbols of the disc and the pointers of the data these
addresses are the starts of the blocks.  An object that several modules carry has one label.

The USA release is labelled first and alone.  The European one follows it, program by program:
an object that both have keeps the USA label, and only what the USA release does not have gets a
label of its own (`D_PAL_...`).  It needs both dumps.

Usage:
  python3 tools/data_places.py --objects <dir> --own-objects <dir>
                                   write the tables from the dumps and the objects of
                                   tools/build.py --out and of its --version pal --out
  python3 tools/data_places.py --objects <dir> --version us      the USA tables alone
  python3 tools/data_places.py --join              apply the reviewed cuts and joins
  python3 tools/data_places.py --check             replay them without writing (no disc needed)

None of these operations certifies a C match.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sys
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass
from functools import lru_cache
from itertools import pairwise
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import link_module as link  # noqa: E402
import rel  # noqa: E402
import versions  # noqa: E402
from level_names import module_order, module_tag  # noqa: E402

CONFIG = ROOT / "config"
SECTIONS = (".data", ".rodata", ".gcc_except_table")
NAME_TABLE = ".sndata"          # the boot keeps its symbols there, in the form of a module
HEADER = "# program\toffset\tsize\tlabel"
JOIN_HEADER = "# label\tnext label\treason"
CUT_HEADER = "# previous\tfragment\toffset\tlabel\treason"
PARTS = "# interior\t"
LABEL = re.compile(r"[A-Za-z_][\w$]*", re.ASCII)
TEXT = re.compile(rb"[\x20-\x7e\t\r\n]+\0+")
TEXTS = re.compile(rb"(?:[\x20-\x7e\t\r\n]*\0)+")
PRINTED = re.compile(rb"[\x20-\x7e\t\r\n]{4}")
WHOLE = re.compile(r"(?:VEC[234]|Vec[234]|MATRIX[34]\w*|Mtx\w*|RGBA|Color|\[\w+\])$")
MARK = re.compile(rb"PsII[a-z0-9 ]{8}[0-9]{4}")     # version mark of a library of the console
ALIGNMENT = 16                  # the largest alignment that leaves zeros behind an object


@dataclass(frozen=True)
class Release:
    """One release of the game: its private files, its tables, and the coverage controls.

    `bounds` holds the start and the end of the counted data of each module, for the checks
    without a disc.  Each run with the disc measures them again before writing anything.
    """
    boot: str
    dump: Path
    tag: str
    config: Path
    bounds: dict[str, tuple[int, int]]


RELEASES = {"us": Release("SCUS_976.23", ROOT / "baserom/us", "", CONFIG, {
    "FE.REL": (0x0F0080, 0x13F500),
    "LEVEL1.REL": (0x24D100, 0x2D5A00),
    "LEVEL2.REL": (0x1F3980, 0x271E80),
    "LEVEL3.REL": (0x276680, 0x300780),
    "LEVEL4.REL": (0x26AC80, 0x2F6480),
    "LEVEL5.REL": (0x1E4E80, 0x25FB00),
    "LEVEL7.REL": (0x23C900, 0x2C2400),
    "LEVEL8.REL": (0x1D1D00, 0x24C580),
    "LEVEL9.REL": (0x274980, 0x2FE400),
    "LEVEL10.REL": (0x24EB80, 0x2D7A00),
    "LEVEL11.REL": (0x265C00, 0x2EEE00),
    "LEVEL13.REL": (0x240100, 0x2C6D80),
    "LEVEL14.REL": (0x276880, 0x300500),
    "LEVEL15.REL": (0x23AD80, 0x2C1F80),
    "LEVEL16.REL": (0x257A80, 0x2E2180),
    "LEVEL17.REL": (0x1DBE00, 0x257A80),
    "LEVEL18.REL": (0x1F5A80, 0x274100),
    "LEVEL19.REL": (0x258F80, 0x2E4100),
    "LEVEL20.REL": (0x1E8580, 0x265580),
    "LEVEL21.REL": (0x26EF80, 0x2F7A00),
    "LEVEL22.REL": (0x25DB80, 0x2E7A00),
    "LEVEL23.REL": (0x1EE200, 0x26B280),
    "LEVEL24.REL": (0x203200, 0x283B00),
    "LEVEL25.REL": (0x27B580, 0x305B00),
    "LEVEL26.REL": (0x1E5480, 0x261480),
    "LEVEL27.REL": (0x1ED280, 0x26A100),
    "LEVEL28.REL": (0x1E6900, 0x263900),
    "LEVEL29.REL": (0x25FA00, 0x2E9D00),
    "LEVEL30.REL": (0x23EB00, 0x2C3680),
    "LEVEL31.REL": (0x229D80, 0x2ADC80),
    "LEVEL32.REL": (0x200600, 0x280400),
}), "pal": Release("SCES_554.96", ROOT / "baserom/pal", "PAL_", CONFIG / "versions/pal", {
    "FE.REL": (0x0F0880, 0x13FE00),
    "LEVEL1.REL": (0x24DA00, 0x2D6400),
    "LEVEL2.REL": (0x1F4200, 0x272780),
    "LEVEL3.REL": (0x276F80, 0x301180),
    "LEVEL4.REL": (0x26B580, 0x2F6E80),
    "LEVEL5.REL": (0x1E5700, 0x260480),
    "LEVEL7.REL": (0x23D200, 0x2C2E00),
    "LEVEL8.REL": (0x1D2600, 0x24CF80),
    "LEVEL9.REL": (0x275280, 0x2FEE00),
    "LEVEL10.REL": (0x24F480, 0x2D8400),
    "LEVEL11.REL": (0x266500, 0x2EF780),
    "LEVEL13.REL": (0x240A00, 0x2C7700),
    "LEVEL14.REL": (0x277180, 0x300F00),
    "LEVEL15.REL": (0x23B680, 0x2C2900),
    "LEVEL16.REL": (0x258400, 0x2E2C80),
    "LEVEL17.REL": (0x1DC700, 0x258400),
    "LEVEL18.REL": (0x1F6380, 0x274B80),
    "LEVEL19.REL": (0x259880, 0x2E4B00),
    "LEVEL20.REL": (0x1E8E80, 0x265F00),
    "LEVEL21.REL": (0x26F900, 0x2F8400),
    "LEVEL22.REL": (0x25E480, 0x2E8480),
    "LEVEL23.REL": (0x1EEB00, 0x26BC80),
    "LEVEL24.REL": (0x203D00, 0x284680),
    "LEVEL25.REL": (0x27BE80, 0x306580),
    "LEVEL26.REL": (0x1E5E00, 0x261F00),
    "LEVEL27.REL": (0x1EDB80, 0x26AA80),
    "LEVEL28.REL": (0x1E7180, 0x264300),
    "LEVEL29.REL": (0x260300, 0x2EA700),
    "LEVEL30.REL": (0x23F380, 0x2C4000),
    "LEVEL31.REL": (0x22A680, 0x2AE680),
    "LEVEL32.REL": (0x201080, 0x280F80),
})}


def expected(version):
    """The counted sections of each program: [(name, start, end)]."""
    release = RELEASES[version]
    sections = {name: [(".data", *bounds)] for name, bounds in release.bounds.items()}
    boot = []
    for line in (CONFIG / "versions" / version / "programs.tsv").read_text(
            encoding="utf-8").splitlines():
        if line.startswith("boot\t"):
            _, name, address, size, *_ = line.split("\t")
            if name in SECTIONS:
                boot.append((name, int(address, 16), int(address, 16) + int(size)))
    if [section[0] for section in boot] != list(SECTIONS):
        raise ValueError("missing boot sections")
    sections[release.boot] = boot
    return sections


def tables(version):
    """(path, sections of each of its programs) of the public tables of a release."""
    release = RELEASES[version]
    for area in ("boot", "levels"):
        yield release.config / area / "data_blocks.tsv", {
            name: parts for name, parts in expected(version).items()
            if (area == "boot") == (name == release.boot)}


def validate_partition(lines, programs):
    rows = iter(lines)
    if next(rows, None) != HEADER:
        raise ValueError("incorrect data table header")
    for program, parts in programs.items():
        seen = set()
        for section, cursor, end in parts:
            while cursor < end:
                row = next(rows, "").split("\t")
                if len(row) != 4 or row[0] != program or int(row[1], 16) != cursor:
                    raise ValueError(f"missing or unordered {program} {section} at {cursor:#x}")
                size, label = int(row[2]), row[3]
                if size <= 0 or cursor + size > end:
                    raise ValueError(f"{program}: bad extent at {cursor:#x}")
                if label in seen or not LABEL.fullmatch(label):
                    raise ValueError(f"{program}: duplicate or invalid label {label}")
                seen.add(label)
                cursor += size
    if next(rows, None) is not None:
        raise ValueError("extra data rows")


def validate(lines, programs):
    """Check each extent and include interior labels in the uniqueness check."""
    validate_partition(fragments(lines), programs)


def read_joins(lines):
    rows = iter(lines)
    if next(rows, None) != JOIN_HEADER:
        raise ValueError("incorrect join table header")
    joins = set()
    for line in rows:
        fields = line.split("\t")
        if len(fields) != 3 or not re.fullmatch("[A-Za-z]+(?: [A-Za-z]+)*", fields[2]):
            raise ValueError(f"expected two labels and a reason in words: {line}")
        first, second, _ = fields
        if not all(LABEL.fullmatch(name) for name in (first, second)):
            raise ValueError(f"invalid label in join: {line}")
        if first == second or (first, second) in joins:
            raise ValueError(f"invalid or repeated join: {line}")
        joins.add((first, second))
    return joins


def fragments(lines):
    """Recover the unjoined rows, including the names of interior addresses."""
    rows = iter(lines)
    yield next(rows, "")
    line = next(rows, None)
    while line is not None:
        program, address, size, label = line.split("\t")
        start = int(address, 16)
        end = start + int(size)
        line = next(rows, None)
        if line is not None and line.startswith(PARTS):
            for part in line[len(PARTS):].split("\t"):
                offset, name = part.split(":")
                at = int(offset, 16)
                if not start < at < end:
                    raise ValueError(f"{program}: invalid interior address {part}")
                yield f"{program}\t0x{start:08X}\t{at-start}\t{label}"
                start, label = at, name
            line = next(rows, None)
        yield f"{program}\t0x{start:08X}\t{end-start}\t{label}"


def read_cuts(lines):
    """{(previous, fragment, size): (offset, label)}: an interior cut of a fragment, or the label
    of a fragment that stands behind another one.

    An offset can name the size of the blocks that it cuts, as `8/120`: the linker puts
    different constants behind one object in different programs.  Without a size (0 here) it
    cuts each block that is longer than the offset.
    """
    rows = iter(lines)
    if next(rows, None) != CUT_HEADER:
        raise ValueError("incorrect cut table header")
    cuts = {}
    for line in rows:
        fields = line.split("\t")
        if len(fields) != 5:
            raise ValueError(f"invalid cut: {line}")
        previous, fragment, offset, label, reason = fields
        names = (fragment, label) if previous == "-" else (previous, fragment, label)
        if (not all(LABEL.fullmatch(name) for name in names)
                or not re.fullmatch(r"0|[1-9][0-9]*(?:/[1-9][0-9]*)?", offset)
                or not re.fullmatch("[A-Za-z]+(?: [A-Za-z]+)*", reason)
                or (offset == "0") != (previous != "-")
                or label in (previous, fragment) or previous == fragment):
            raise ValueError(f"invalid cut: {line}")
        at, size = (int(part) for part in (offset + "/0").split("/")[:2])
        if (previous, fragment, size) in cuts or 0 < size <= at:
            raise ValueError(f"invalid cut: {line}")
        cuts[previous, fragment, size] = at, label
    return cuts


def refine_fragments(blocks, cuts, replay, unused):
    """Apply reviewed boundaries within a section. Replaying a cut checks its label."""
    interior = defaultdict(list)
    for key in cuts:
        if key[0] == "-":
            interior[key[1]].append(key)
    result = []
    previous = None
    for i, (at, size, name) in enumerate(blocks):
        key = previous, name, 0
        if key in cuts:
            unused.discard(key)
            name = cuts[key][1]
        elif key in replay:
            unused.discard(replay[key])
        following = blocks[i + 1][2] if i + 1 < len(blocks) else None
        while name in interior:
            unused.difference_update(key for key in interior[name]
                                     if cuts[key] == (size, following))
            key = "-", name, size
            if key not in cuts:
                key = "-", name, 0
            if key not in cuts or size <= cuts[key][0]:
                break
            unused.discard(key)
            offset, tail = cuts[key]
            result.append((at, offset, name))
            previous, at, size, name = name, at + offset, size - offset, tail
        result.append((at, size, name))
        previous = name
    return result


def join_tables(inputs, joins, cuts=None):
    """Refine boundaries and check all edges before collapsing chains."""
    outputs = {}
    unused = joins.copy()
    cuts = cuts or {}
    unused_cuts = set(cuts)
    replay = {(prev, label, 0): (prev, name, 0) for (prev, name, _), (offset, label) in cuts.items()
              if offset == 0}
    if len(replay) != sum(offset == 0 for offset, _ in cuts.values()) or replay.keys() & cuts.keys():
        raise ValueError("ambiguous cut labels")
    for path, (lines, scope) in inputs.items():
        raw = list(fragments(lines))
        validate_partition(raw, scope)
        rows = iter(raw[1:])
        result = [HEADER]
        for program, sections in scope.items():
            blocks = []
            positions = {}
            for section, at, end in sections:
                pieces = []
                while at < end:
                    _, _, size, name = next(rows).split("\t")
                    pieces.append((at, int(size), name))
                    at += int(size)
                for piece in refine_fragments(pieces, cuts, replay, unused_cuts):
                    name = piece[2]
                    if name in positions:
                        raise ValueError(f"{program}: duplicate fragment {name}")
                    positions[name] = section, len(blocks)
                    blocks.append(piece)
            for a, b in joins:
                if a in positions and b in positions:
                    section, index = positions[a]
                    if positions[b] != (section, index + 1):
                        raise ValueError(f"{path}: {program}: {a} and {b} are not adjacent")
                    unused.discard((a, b))
            i = 0
            while i < len(blocks):
                start, size, first = blocks[i]
                parts = []
                i += 1
                while i < len(blocks) and (blocks[i - 1][2], blocks[i][2]) in joins:
                    at, length, name = blocks[i]
                    parts.append(f"0x{at:08X}:{name}")
                    size += length
                    i += 1
                result.append(f"{program}\t0x{start:08X}\t{size}\t{first}")
                if parts:
                    result.append(PARTS + "\t".join(parts))
        validate_partition((line for line in result if not line.startswith(PARTS)), scope)
        outputs[path] = "\n".join(result) + "\n"
    if unused_cuts:
        raise ValueError(f"unused cut: {min(unused_cuts)}")
    if unused:
        a, b = min(unused)
        raise ValueError(f"no program contains both {a} and {b}")
    return outputs


def reviewed_tables(generated=None):
    """The public tables after the reviewed cuts and joins: {path: text}."""
    inputs = {}
    for version in RELEASES:
        for path, scope in tables(version):
            text = (generated or {}).get(path) or path.read_text(encoding="utf-8")
            inputs[path] = text.splitlines(), scope
    joins = read_joins((CONFIG / "data_joins.tsv").read_text(encoding="utf-8").splitlines())
    cuts = read_cuts((CONFIG / "data_cuts.tsv").read_text(encoding="utf-8").splitlines())
    return join_tables(inputs, joins, cuts)


# --------------------------------------------------------------------------
# The declarations of the sources
# --------------------------------------------------------------------------

# A restricted declarator reader. Unknown layouts remain open. Do not infer a
# record's end from padding fields unless every member has a known EE layout.
COMMENTS = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
DECL = re.compile(r'\bextern\s+(?:"C"\s+)?([^;{}]+);')
NAME = re.compile(r"([\w$]+)\s*((?:\s*\[[^\]]*\])*)$")
ASM = re.compile(r'\s*__asm__?\s*\(\s*"([^"]+)"\s*\)')
OPEN_RECORD = re.compile(r'\bextern\s+(?:"C"\s+)?(struct(?:\s+\w+)?\s*\{[^{}]+\}\s*\**)'
                         r"\s*([\w$]+)\s*;")
RECORD = re.compile(r"typedef\s+struct(?:\s+\w+)?\s*\{([^{}]+)\}\s*(\w+)\s*;")
WIDTH = {"char": 1, "short": 2, "short int": 2, "int": 4, "float": 4,
         "double": 8, "long": 8, "long int": 8, "long long": 8, "long long int": 8}


def declarations(text):
    for match in OPEN_RECORD.finditer(text):
        yield match[2], " ".join(match[1].split())
    for match in DECL.finditer(text):
        line = " ".join(match[1].split())
        if "(" in ASM.sub("", line):
            alias = ASM.search(line)
            pointer = re.fullmatch(r"(.+?)\(\s*\*\s*(?:const\s+|volatile\s+)*([\w$]+)"
                                   r"(\[\w*\])?\s*\)\s*(\(.*\))",
                                   ASM.sub("", line).strip())
            if pointer:
                kind = pointer[1] + "(*" + (pointer[3] or "") + ")" + pointer[4]
                yield alias[1] if alias else pointer[2], kind
            continue
        base = ""
        for part in line.split(","):
            alias = ASM.search(part)
            part = ASM.sub("", part).strip()
            item = NAME.search(part)
            if not item:
                break
            prefix = part[:item.start()].strip()
            if not base:
                base = prefix.rstrip("* ")
                kind = prefix
            else:
                kind = (base + " " + prefix).strip()
            if kind:
                yield alias[1] if alias else item[1], kind + item[2]


def layout(kind, records):
    base, _, tail = kind.partition("[")
    base = re.sub(r"\b(const|volatile|signed|unsigned)\b", "", base).strip() or "int"
    if kind.startswith("struct ") and "{" in kind and kind.endswith("*"):
        return 4, 4
    if kind.startswith("struct ") and "{" in kind:
        return records_in("typedef " + kind + " Anonymous;").get("Anonymous")
    if "*" in base:
        size = alignment = 4
    elif base in WIDTH:
        size = alignment = WIDTH[base]
    elif base in records:
        size, alignment = records[base]
    else:
        return None
    if tail:
        for dim in re.findall(r"\[([^\]]*)\]", "[" + tail):
            if not re.fullmatch(r"(?:[1-9][0-9]*|0[xX][0-9a-fA-F]+)", dim.strip()):
                return None
            size *= int(dim, 0)
    return size, alignment


def members(body):
    """The members of a record, one declaration for each name."""
    for line in body.strip().rstrip(";").split(";"):
        first, *others = line.strip().split(",")
        yield first.strip()
        field = NAME.search(first.strip())
        if field and others:
            base = first.strip()[:field.start()].rstrip("* ")
            for other in others:
                yield base + " " + other.strip()


def records_in(text):
    records = {}
    for base, name in re.findall(r"\btypedef\s+([\w ]+?)\s+(\w+)\s*;", text):
        if info := layout(base, records):
            records[name] = info
    for body, name in RECORD.findall(text):
        size, align = 0, 1
        for member in members(body):
            field = NAME.search(member)
            if not field or "(" in member or ":" in member:
                break
            info = layout(member[:field.start()].strip() + field[2], records)
            if not info:
                break
            width, a = info
            size = (size + a - 1) // a * a + width
            align = max(align, a)
        else:
            records[name] = ((size + align - 1) // align * align, align)
    return records


def evidence(text):
    text = COMMENTS.sub(" ", text)
    aliases = dict(re.findall(r"(?m)^\s*#\s*define\s+(\w+)\s+([\w$]+)[ \t]*$", text))
    records = records_in(text)
    structs = {name for _, name in RECORD.findall(text)}
    result = {}
    for name, kind in declarations(text):
        info = layout(kind, records)
        result[aliases.get(name, name)] = kind, info[0] if info else None, (
            "[" in kind or kind.endswith("}") or
            re.sub(r"\b(const|volatile)\b", "", kind).strip() in structs)
    return result


# --------------------------------------------------------------------------
# One program
# --------------------------------------------------------------------------

class Program:
    """The counted sections of a program, and what is known about the addresses in them."""
    def __init__(self, version, name, sections, data, base=0):
        self.key = version, name
        self.sections = sections
        self.data = data
        self.base = base
        self.starts = {start for _, start, _ in sections}
        self.symbols = {}                       # name -> address, of the disc
        self.evidence = defaultdict(set)        # address -> {(name, source, declared type)}
        self.constants = defaultdict(set)       # address -> {(source, kind)}
        self.votes = defaultdict(Counter)       # address -> (type, size, is an array or a record)
        self.fixed = {}                         # address -> exact size
        self.links = defaultdict(set)           # identity of an object -> its addresses
        self.targets = {}                       # site of a local pointer -> address
        self.imports = {}                       # site of a named pointer -> (name, addend)
        self.code = {}                          # function -> (size, identity)
        self.known = {}                         # address -> label of the same block in the USA release

    def contains(self, at):
        return any(start <= at < end for _, start, end in self.sections)

    def mark(self, at, identity=None):
        if self.contains(at):
            self.starts.add(at)
            if identity:
                self.links[identity].add(at)

    def name(self, symbol, at):
        self.symbols[symbol] = at
        self.mark(at, ("symbol", symbol))

    def declare(self, at, source, name, decl):
        """A source names an address, with the type of its declaration if it was understood."""
        if not self.contains(at):
            return
        self.mark(at, ("source", usa_source(source), name))
        self.links["name", name].add(at)
        if decl:
            kind, size, aggregate = decl
            self.evidence[at].add((name, source, kind))
            if name.startswith("_vt$"):
                size = None                 # a source needs the address of a table, not its type
            self.votes[at][kind, size, aggregate] += 1

    def index_users(self):
        """Prepare `sources` and `users`: {address: the sources, the functions that name it}."""
        functions = defaultdict(set)
        for symbol, at in self.symbols.items():
            if at in self.code:
                functions[self.code[at][1]].add(symbol)
        self.sources, self.users = defaultdict(set), defaultdict(frozenset)
        for (kind, *key), offsets in self.links.items():
            if kind in ("source", "constant"):
                source = usa_source(key[0])
                for at in offsets:
                    self.sources[at].add(source)
                    self.users[at] |= functions.get(source, set())

    def content(self, start, end):
        return self.data[start - self.base:end - self.base]

    def width(self, at):
        """The size on which the declarations agree (three out of four), or 0."""
        if at in self.fixed:
            return self.fixed[at]
        sizes = Counter()
        for (_kind, size, _aggregate), count in self.votes.get(at, {}).items():
            if size:
                sizes[size] += count
        size, count = max(sizes.items(), key=lambda item: (item[1], item[0]), default=(0, 0))
        return size if 4 * count >= 3 * sum(sizes.values()) else 0

    def aggregate(self, at):
        return any(aggregate for _kind, _size, aggregate in self.votes.get(at, ()))

    def whole(self, at):
        """Whether the declarations give the whole object.

        They do for a scalar, an array with a bound, a vector, a matrix and a colour, but not
        where a source leaves the bound open.
        """
        return at in self.fixed or all(not aggregate and size or WHOLE.search(kind)
                                       for kind, size, aggregate in self.votes.get(at, ()))

    def split(self):
        """The blocks: {start: end}.

        Only an extent that is certain hides the addresses inside it: a switch table, or an
        array or a record that every source declares with one size.  A symbol of the disc always
        starts a block, and so does the version mark of a library.  The bytes between two starts
        belong to the first one, apart from what can only be another object: see `tail`.
        """
        self.blocks = {}
        marks = {start + found.start() for _, start, end in self.sections
                 for found in MARK.finditer(self.content(start, end))}
        self.starts |= marks
        self.fixed |= {at: 16 for at in marks}
        named = sorted(at for at in marks | set(self.symbols.values()) if self.contains(at))
        for _, start, end in self.sections:
            points = sorted(at for at in self.starts if start <= at < end) + [end]
            cuts, taken = [], start
            for a, b in pairwise(points):
                if a < taken:
                    continue
                cuts.append(a)
                size = self.width(a)
                if size and a + size <= end and (a in self.fixed or self.aggregate(a)):
                    i = bisect_right(named, a)
                    taken = min(a + size, named[i] if i < len(named) else end)
                    b = points[bisect_left(points, max(taken, a + 1))]
                cuts += self.tail(a, min(a + size, b), b)
            self.blocks.update(pairwise(sorted({*cuts, end})))
        self.split_repeated()

    def split_repeated(self):
        """Cut the bytes behind a record where the same bytes are an object elsewhere."""
        def signature(start, end):
            raw, texts = bytearray(self.content(start, end)), []
            for site in range(start + -start % 4, end - 3, 4):
                if site in self.targets:
                    raw[site - start:site - start + 4] = bytes(4)
                    texts.append(self.content(self.targets[site], self.targets[site] + 256)
                                 .partition(b"\0")[0])
            return bytes(raw), tuple(texts)

        known = {signature(start, end) for start, end in self.blocks.items()
                 if end - start >= ALIGNMENT}
        for start, end in list(self.blocks.items()):
            stop = start + self.width(start)
            while start < stop and end - stop >= ALIGNMENT:
                if signature(stop, end) in known:
                    self.blocks[start], self.blocks[stop] = stop, end
                    break
                if any(self.content(stop, stop + 4)) or stop in self.targets:
                    break
                stop += 4
        self.blocks = dict(sorted(self.blocks.items()))

    def tail(self, at, stop, end):
        """The starts between an object and the next address that anything names.

        `stop` is the end of its declared type, or `at` for a type without a size.  Zeros that
        align the next object stay with this one.  A longer run of zeros, what follows a number,
        a pointer or a counted array, and the texts are objects of their own: the compiler keeps
        the constants of a header in every file, also where no code uses them.  A record in a
        source can be shorter than the object, so other bytes behind a record stay with it.
        """
        rest = self.content(stop, end)
        if not any(rest):
            return [stop] if stop > at and len(rest) >= ALIGNMENT else []
        cuts = self.literals(at if stop == at else stop, end)
        if stop > at and self.whole(at):
            cuts.append(stop + -stop % 4)
        return cuts

    def literals(self, at, end):
        """The start of each run of texts in a range that nothing names, and of what follows it.

        The compiler puts a text on a multiple of eight and fills only up to the next one.  A
        text at the start of the range is an object; the texts of a run stay together.  Four
        printed bytes can be a number, so a short text needs another one behind it.  Texts at
        equal distances are names inside the records of a table.
        """
        runs, run = [], None                    # [start, end, number of texts, longest]
        place = at if at in self.starts else at + -at % 8
        while place < end:
            text = TEXT.match(self.content(place, end))
            size = len(text[0].rstrip(b"\0")) + 1 if text else 0
            following = min(place + size + -(place + size) % 8, end)
            if (text and (run or size > 4) and place + len(text[0]) >= following
                    and (place == at or not PRINTED.fullmatch(self.content(place - 4, place)))
                    and not self.pointers(place, place + size)):
                run = run or [place, place, 0, 0]
                run[1:] = following, run[2] + 1, max(run[3], size)
                place = following
                continue
            if run and any(self.content(place, place + 8)):
                runs.append([run[0], place, *run[2:]])
                run = None
            place += 8 + -place % 8
        if run:
            runs.append([run[0], end, *run[2:]])
        cuts = set()
        for i, (start, stop, count, longest) in enumerate(runs):
            if count == 1 and (longest < 8 and not (start == at and self.characters(at)) or any(
                    len({b[0] - a[0] for a, b in pairwise(runs[j:j + 3])}) == 1
                    for j in range(max(i - 2, 0), min(i + 1, len(runs) - 2)))):
                continue
            cuts.update((start, stop))
            if start == at in self.starts and count > 1:
                text = TEXT.match(self.content(at, end))[0]
                cuts.add(at + len(text.rstrip(b"\0")) + 8 & ~7)
        return sorted(cut for cut in cuts if at < cut < end)

    def characters(self, at):
        return any(re.match(r"(?:const |unsigned |signed )*char\b", kind)
                   for kind, _size, _aggregate in self.votes.get(at, ()))

    def text(self, at, end):
        """Whether a block holds texts only, or is the empty text that only pointers reach."""
        raw = self.content(at, end)
        if not any(raw):
            return len(raw) == 8 and at not in self.sources
        return bool(TEXTS.fullmatch(raw) and raw[0] and
                    (self.characters(at) or len(raw.partition(b"\0")[0]) > 1))

    def pointers(self, start, end):
        return any(site in self.targets or site in self.imports
                   for site in range(start + -start % 4, end, 4))


def bss_start(retail):
    """SNR2 has no header for its zero-filled storage; the module holds it as zero bytes.

    The linker starts it at the first 128-byte boundary behind the last data.  The first
    address of that tail that the module uses lies 16 bytes behind this boundary (8 in the
    frontend).  Reject a module where it is farther away, or that has a fixup in the tail.
    """
    last = len(retail.data.rstrip(b"\0"))
    start = last + -last % 128
    used = {value for value in local_targets(retail).values() if value >= last}
    if min(used, default=0) not in range(start, start + 17) or max(retail.packed) >= last:
        raise ValueError(f"{retail.name}: ambiguous zero tail")
    return start


def local_targets(retail):
    """{site: address} of the local fixups of a module, a HI16 with its LO16."""
    targets = {}
    head = rel.HEADER.unpack_from(retail.whole)
    for row in rel.iter_packed_relocations(retail.whole, head[13], head[1]):
        if row.kind == 3:
            targets[row.site] = retail.word(row.site)
        elif row.kind == 1:
            targets[row.site] = ((retail.word(row.site) & 0xFFFF) << 16) + link.signed16(
                retail.word(row.low_site))
    return targets


def same_code(retail, at, source):
    """Whether the code of an object is that of the program, without its address fields."""
    masks = {reloc.offset: 0xFC000000 if reloc.kind == link.R_26 else
             0xFFE0003F if reloc.kind == link.R_15_S3 else 0xFFFF0000 for reloc in source.relocs}
    ours, theirs = bytearray(source.text), bytearray(retail.bytes_at(at, at + len(source.text)))
    for block in (ours, theirs):
        for offset, mask in masks.items():
            link.WORD.pack_into(block, offset, link.WORD.unpack_from(block, offset)[0] & mask)
    return ours == theirs


def link_plan(retail, rows, objects, pins):
    """(plan of the link, its rows, sources left out) of one program.

    An object whose hash is not the recorded one serves only where its code is that of the
    program: then its relocations name the same addresses.  A row can name a directory of its
    own; without a recorded hash (another release than the USA one) the code is always compared.
    """
    placed, used, missing = [], [], []
    for row in sorted(rows, key=lambda item: int(item["offset"], 0)):
        source, at = row["source"], int(row["offset"], 0)
        path = Path(row.get("objects") or objects) / (Path(source).stem + ".o")
        try:
            item, pinned = checked_object(str(path), int(row["size"]), pins.get(source))
            if not pinned and not same_code(retail, at, item):
                raise ValueError("other code")
        except (OSError, ValueError, StopIteration):
            missing.append(source)
            continue
        placed.append((at, item))
        used.append(row)
    plan = link.Plan(retail, placed)
    plan.build()
    return plan, used, missing


OBJECTS, DECLARATIONS = {}, {}


def checked_object(path, size, pin):
    if (path, size) not in OBJECTS:
        data = Path(path).read_bytes()
        OBJECTS[path, size] = (link.read_object(data, size),
                               hashlib.sha256(data).hexdigest() == pin)
    return OBJECTS[path, size]


@lru_cache(maxsize=None)
def usa_source(source):
    """The USA source that a source of another release is a variant of, or the source itself.

    Both use the same objects under the same names, so they identify them in the same way.
    """
    home = re.sub(r"^src/[a-z]+/(?=(?:boot|levels)/)", "src/", source)
    return home if home != source and (ROOT / home).is_file() else source


def declared(source):
    if source not in DECLARATIONS:
        DECLARATIONS[source] = evidence((ROOT / source).read_text(encoding="utf-8"))
    return DECLARATIONS[source]


def add_sources(program, plan, rows):
    """Enter the names and the constants that the sources of a program use.

    Returns the names that the boot program gives: [(name, source, declaration)].
    """
    imported = []
    for (at, source), row in zip(plan.placed, rows, strict=True):
        file = row["source"]
        program.code[at] = len(source.text), usa_source(file)
        names = {reloc.name for reloc in source.relocs if reloc.name}
        for name in sorted(names - plan.defines.keys()):
            if name in plan.measured:
                program.declare(plan.measured[name], file, name, declared(file).get(name))
            else:
                imported.append((name, file, declared(file).get(name)))
        for name, size in source.statics:
            if program.contains(plan.measured.get(name, -1)):
                program.fixed[plan.measured[name]] = size
        places = {addend: value for reloc, addend, value in plan.pairs(at, source) if reloc.rodata}
        if not places:
            continue
        entries = {offset for offset, _target in source.tables}
        for offset, value in places.items():
            stop = offset
            while stop in entries and (stop == offset or stop not in places):
                stop += 4
            program.mark(value, ("constant", file, offset))
            program.constants[value].add((file, "switch table" if stop > offset else "constant"))
            if stop > offset:
                program.fixed[value] = stop - offset
    return imported


def recorded(data, digest):
    """Whether a program has the recorded hash, a SHA-256 or a SHA-1."""
    return digest in (hashlib.sha256(data).hexdigest(), hashlib.sha1(data).hexdigest())


def read_boot(version, objects, found):
    """The boot program, with the symbols that it keeps for the modules."""
    from boot_inventory import inventory                        # noqa: PLC0415

    release = RELEASES[version]
    path = release.dump / release.boot
    whole = path.read_bytes()
    if not recorded(whole, found.pinned[release.boot]):
        raise ValueError(f"{release.boot}: not the recorded program")
    code = inventory(path, [(int(row["offset"], 0), int(row["size"])) for row in found.boot])
    retail = link.read_boot(release.boot, whole, (code["base"], code["base"] + len(code["text"])))
    program = Program(version, release.boot, expected(version)[release.boot], retail.data, retail.base)
    for name, at in boot_symbols(retail, whole):
        program.name(name, at)
    plan, rows, missing = link_plan(retail, found.boot, objects, object_pins(version, "boot"))
    add_sources(program, plan, rows)
    add_boot_pointers(program)
    return program, missing, plan.problems


def object_pins(version, area):
    """{source: recorded hash of its object}.

    The hash of a USA object says nothing about its places in another release, where the code
    must be compared; such a release has none here.
    """
    if not versions.get(version).primary:
        return {}
    return {row["source"]: row["object_sha256"]
            for row in link.rows_of(RELEASES[version].config / area / "body_sources.tsv")}


def boot_symbols(retail, whole):
    """(name, address) of the symbols in the name table of the boot program."""
    head = link.ELF_HEADER.unpack_from(whole)
    sections = [link.ELF_SECTION.unpack_from(whole, head[6] + index * link.ELF_SECTION.size)
                for index in range(head[12])]
    titles = sections[head[13]][4]
    start, = [section[3] for section in sections
              if whole.startswith(NAME_TABLE.encode() + b"\0", titles + section[0])]
    table = rel.HEADER.unpack_from(retail.data, start - retail.base)
    for index in range(table[4]):
        name, address, *_ = rel.SYMBOL.unpack_from(
            retail.data, table[3] - retail.base + index * rel.SYMBOL.size)
        text = retail.data[name - retail.base:retail.data.index(b"\0", name - retail.base)]
        if text and address:
            yield text.decode("ascii"), address


def add_boot_pointers(program):
    """The boot program has no fixups left: take the words that can only be pointers.

    Such a word holds the address of a block that is known otherwise, or of a text.
    """
    known = set(program.starts)
    for _, start, end in program.sections:
        for site in range(start + -start % 4, end - 3, 4):
            target = int.from_bytes(program.content(site, site + 4), "little")
            if not program.contains(target):
                continue
            text = (program.content(target - 1, target) == b"\0" and
                    re.match(rb"[\x20-\x7e\t\r\n]{3,}\0", program.content(target, target + 512)))
            if target in known or (text and target % 4 == 0):
                program.targets[site] = target
                program.mark(target)


def read_module(version, name, rows, pins, objects, digest, names):
    """One module: (program, names for the boot, sources left out, problems of the plan).

    `names` gives the USA symbol of a function that has another one in this release.
    """
    release = RELEASES[version]
    whole = (release.dump / "BIN" / name).read_bytes()
    if not recorded(whole, digest):
        raise ValueError(f"{name}: not the recorded module")
    retail = link.read_module(name, whole)
    start, end = retail.code[1], bss_start(retail)
    program = Program(version, name, [(".data", start, end)], retail.data[:end])
    for symbol, at in retail.exports.items():
        program.name(names.get(symbol, symbol), at)
    plan, rows, missing = link_plan(retail, rows, objects, pins)
    imported = add_sources(program, plan, rows)
    functions = sorted(program.code)
    for site, target in local_targets(retail).items():
        if site >= start:
            program.targets[site] = target
            program.mark(target)
        else:
            # A routine without a source names its data only in its own code.
            index = bisect_right(functions, site) - 1
            if index < 0 or site >= functions[index] + program.code[functions[index]][0]:
                program.mark(target)
    for site, (symbol, kind, addend) in retail.named.items():
        if site >= start and kind == link.R_32:
            program.imports[site] = symbol, addend
    for symbol, at in retail.exports.items():
        if at < start and at not in program.code:
            program.code[at] = 4, symbol
    return program, imported, missing, plan.problems


def read_programs(version, objects, own_objects=None, jobs=4):
    """Every program of a release, the boot first."""
    release = versions.get(version)
    found = link.usa_release() if release.primary else link.other_release(release, own_objects)
    boot, missing, problems = read_boot(version, objects, found)
    pins, bodies, digests = object_pins(version, "levels"), found.levels, found.pinned
    if set(bodies) != set(RELEASES[version].bounds) or set(digests) != {*bodies, RELEASES[version].boot}:
        raise ValueError(f"{version}: other modules")
    usa_names = defaultdict(dict)
    for name, renamed in found.names.items():
        usa_names[name] = {there: ours for ours, there in renamed.items()}
    programs, missing, problems = [boot], set(missing), list(problems)
    with ProcessPoolExecutor(jobs) as pool:
        for program, imported, left, found in pool.map(read_module, *zip(*[
                (version, name, bodies[name], pins, objects, digests[name], usa_names[name])
                for name in sorted(bodies, key=order)], strict=True)):
            programs.append(program)
            missing.update(left)
            problems += found
            for name, source, decl in imported:
                boot.declare(boot.symbols.get(name, -1), source, name, decl)
            print(program.key[1], "data", *[f"{a:#x}..{b:#x}" for _, a, b in program.sections],
                  "starts", len(program.starts), flush=True)
    return programs, sorted(missing), problems


# --------------------------------------------------------------------------
# One label for an object in all its programs
# --------------------------------------------------------------------------

class Groups:
    """Disjoint sets of placements. No set can contain a program twice.

    `symbols` holds the symbols of the disc at each place, `owners` the named functions and
    blocks that use it: see `differ`.
    """
    def __init__(self, symbols=None, owners=None):
        self.parent = {}
        self.members = {}
        self.symbols = symbols or {}
        self.owners = owners or {}
        self.known = {}                 # set -> its label in the USA release, which stays
        self.conflicts = Counter()
        self.rejected = set()
        self.tables = {}

    def find(self, key):
        if key not in self.parent:
            return key
        self.parent[key] = self.find(self.parent[key])
        return self.parent[key]

    def join(self, left, right, reason):
        a, b = self.find(left), self.find(right)
        if a == b:
            return
        x, y = self.members.get(a, {a[0]}), self.members.get(b, {b[0]})
        if x & y:
            self.conflicts[reason] += 1
            return
        if what := self.differ(a, b, reason):
            self.conflicts[what] += 1
            return
        if len(x) < len(y):
            a, b, x, y = b, a, y, x
        self.parent[b] = a
        x.update(y)
        self.members[a] = x
        self.members.pop(b, None)
        symbols = [self.symbols.pop(key, frozenset()) for key in (a, b)]
        self.symbols[a] = symbols[0] & symbols[1] or symbols[0] | symbols[1]
        self.owners[a] = self.owners.get(a, frozenset()) | self.owners.pop(b, frozenset())
        if known := self.known.pop(a, None) or self.known.pop(b, None):
            self.known[a] = known

    def differ(self, a, b, reason):
        """Why two sets are different objects, although names or content seem to unite them.

        Each program that has an object exports its symbol, so a place without this symbol is
        another object.  Equal content is no proof where both places have owners and none owns
        both: two classes can hold the same numbers.  A text is the same for all.
        """
        x, y = self.known.get(a), self.known.get(b)
        if x != y and x and y:
            return "other object"
        if reason in ("symbol", "source"):
            return None
        x, y = self.symbols.get(a), self.symbols.get(b)
        if (x or y) and not (x and y and x & y):
            return "other symbol"
        x, y = self.owners.get(a), self.owners.get(b)
        if x and y and not x & y and reason not in ("constant", "name"):
            return "other owner"
        return None


def subsequence(left, right):
    """Longest common subsequence as index pairs (sparse repeated-key LIS)."""
    positions = defaultdict(list)
    for j, key in enumerate(right):
        positions[key].append(j)
    ends, paths = [], []
    for i, key in enumerate(left):
        for j in reversed(positions.get(key, ())):
            n = bisect_left(ends, j)
            node = (i, j, paths[n - 1] if n else None)
            if n == len(ends):
                ends.append(j)
                paths.append(node)
            elif ends[n] != j:
                ends[n], paths[n] = j, node
    result = []
    tail = paths[-1] if paths else None
    while tail:
        i, j, tail = tail
        result.append((i, j))
    return result[::-1]


class Section:
    """A section indexed by block, with local pointers separate from their bytes."""
    def __init__(self, p, start, end):
        self.p = p
        self.points = [a for a in p.blocks if start <= a < end] + [end]
        self.places = [(p.key, a) for a in self.points[:-1]]
        self.sites = sorted(p.targets.keys() | p.imports.keys())
        code = sorted(p.code)
        self.kinds = {}
        for site in self.sites:
            if site in p.imports:
                kind = ("import", *p.imports[site])
            else:
                target = p.targets[site]
                if target >= end:
                    kind = ("bss",)
                elif target >= start:
                    kind = ("data",)
                else:
                    i = bisect_right(code, target) - 1
                    kind = ("unknown", p.key, target)
                    if i >= 0:
                        size, shape = p.code[code[i]]
                        if target - code[i] < size:
                            kind = ("code", shape, target - code[i])
            self.kinds[site] = kind
        self.keys = [self.signature(a, b) for a, b in pairwise(self.points)]
        self.counts = Counter(self.keys)
        self.strong = [len(raw) >= 8 and bool(sites or any(raw)) for raw, sites in self.keys]
        # Code and BSS targets participate in the alias check, but never
        # receive data labels. Equal code shapes can occur at several addresses.
        self.refs = [[(p.key, p.targets[a + offset]) for offset, kind in sites
                      if kind[0] in ("data", "bss", "code")]
                     for (_, a), (_, sites) in zip(self.places, self.keys)]

    def signature(self, a, b):
        lo, hi = bisect_left(self.sites, a), bisect_left(self.sites, b)
        raw = self.p.content(a, b)
        if lo == hi:
            return raw, ()
        masked = bytearray(raw)
        sites = []
        for site in self.sites[lo:hi]:
            if site + 4 > b:
                # A partial field cannot be compared as a pointer.
                return raw, ((site - a, ("partial", self.p.key)),)
            masked[site-a:site-a+4] = bytes(4)
            sites.append((site - a, self.kinds[site]))
        return bytes(masked), tuple(sites)


def unite(groups, x, y, pairs, reason):
    """Check the whole proposal, including aliases among its targets, before joining."""
    edges = []
    for i, j in pairs:
        edges.append((x.places[i], y.places[j]))
    # A target can itself be a table. Traverse equal signatures before
    # committing any edge, including through cycles and repeated pointers.
    seen = set()
    pending = Groups()
    for left, right in edges:
        if (left, right) in seen:
            continue
        seen.add((left, right))
        a, b = groups.find(left), groups.find(right)
        if ((a != b or (reason == "target" and len(seen) == 1))
                and left in groups.tables and right in groups.tables):
            key, refs = groups.tables[left]
            other, targets = groups.tables[right]
            if key == other:
                edges.extend(zip(refs, targets, strict=True))
        if a == b:
            continue
        for key in (a, b):
            if key not in pending.members and key not in pending.parent:
                pending.members[key] = groups.members.get(key, {key[0]}).copy()
                pending.symbols[key] = groups.symbols.get(key, frozenset())
                pending.owners[key] = groups.owners.get(key, frozenset())
                if key in groups.known:
                    pending.known[key] = groups.known[key]
        pending.join(a, b, reason)
        if pending.conflicts:
            proposal = reason, left, right
            if proposal not in groups.rejected:
                groups.rejected.add(proposal)
                groups.conflicts[next(iter(pending.conflicts))] += 1
            return False
    for left, right in edges:
        groups.join(left, right, reason)
    return True


def carry_cut(section, cut, cuts):
    base = section.points[bisect_right(section.points, cut) - 1]
    if (cut != base and base not in section.p.known and base + section.p.width(base) <= cut
            and not any(cut-d in section.kinds for d in (1, 2, 3))):
        cuts[section.p].add(cut)


def refine(x, y, i, j, cuts, stop_x, stop_y):
    """Carry interior boundaries across an equal span starting at a shared object."""
    a, b = x.points[i], y.points[j]
    u, v = i + 1, j + 1
    while u <= stop_x and v <= stop_y:
        m, n = x.points[u] - a, y.points[v] - b
        if m == n:
            if x.signature(a, a+m) != y.signature(b, b+n):
                return
            for src, dst, first, last, delta in ((x, y, i, u, b-a), (y, x, j, v, a-b)):
                for at in src.points[first+1:last]:
                    carry_cut(dst, at + delta, cuts)
            return
        if m < n:
            u += 1
        else:
            v += 1


def keyed_records(groups, x, y, a, b, c, d):
    """A run of distinct keys alternating with data pointers has an 8-byte stride.

    Keep both field boundaries. Compare complete records in order and require
    corroboration from another record or the independently shared target.
    """
    def records(s, start, stop):
        rows = {}
        for i in range(max(0, start), stop-1):
            raw, sites = s.keys[i]
            if (len(raw) == 4 and not sites and any(raw)
                    and s.keys[i+1][1] == ((0, ("data",)),) and len(s.keys[i+1][0]) == 4):
                rows[i] = raw
        counts = Counter(rows.values())
        return [(i, key) for i, key in rows.items() if counts[key] == 1 and
                sum(h in rows for h in (i-4, i-2, i+2, i+4)) >= 2]

    u, v = records(x, a, c), records(y, b, d)
    matches = subsequence([key for _, key in u], [key for _, key in v])
    if len(matches) < 3:
        return
    points = [(u[i][0], v[j][0]) for i, j in matches]
    for k, (i, j) in enumerate(points):
        if (groups.find(x.refs[i+1][0]) == groups.find(y.refs[j+1][0]) or
                any(0 <= k+h < len(points) and points[k+h] == (i+2*h, j+2*h) for h in (-1, 1))):
            unite(groups, x, y, [(i, j), (i+1, j+1)], "record")


def pointer_runs(groups, x, y, a, b, c, d):
    """Recognise split tables by the order of their already shared pointees.

    A relocation can cut each record into two short fields. Require distinct
    matching targets on both sides and an exact intervening layout. Leave
    isolated pointer words and the two outer records to the normal gap test.
    """
    def records(section, start, stop):
        return {i: groups.find(section.refs[i][0]) for i in range(start+1, stop)
                if len(section.refs[i]) == 1 and len(section.keys[i][0]) == 4}

    u, v = records(x, a, c), records(y, b, d)
    if min(len(u), len(v)) < 3:
        return
    nx, ny = Counter(u.values()), Counter(v.values())
    positions = {key: j for j, key in v.items() if nx[key] == ny[key] == 1}
    points = [(i, positions[key]) for i, key in u.items() if key in positions]
    for (i, j), (k, l), (m, n) in zip(points, points[1:], points[2:]):
        if k-i == l-j and m-k == n-l and x.keys[i:m+1] == y.keys[j:n+1]:
            unite(groups, x, y, zip(range(i+1, m), range(j+1, n)), "table")


def propagate(groups, sections):
    """Compare shared tables even when their order differs between programs."""
    groups.tables = {s.places[i]: (s.keys[i], refs) for s in sections
                     for i, refs in enumerate(s.refs) if refs}
    tables = defaultdict(list)
    for section in sections:
        for i, refs in enumerate(section.refs):
            if not refs:
                continue
            key = groups.find(section.places[i]), section.keys[i]
            choices = tables[key]
            for other, j in choices:
                if unite(groups, section, other, [(i, j)], "target"):
                    break
            else:
                choices.append((section, i))


def align(groups, x, y, cuts):
    anchors = [(i, y.index[key]) for key, i in x.index.items() if key in y.index]
    if any(j >= n for (_, j), (_, n) in pairwise(anchors)):
        anchors = subsequence(x.index, y.index)
    # Ignore crossing anchors for order only. They retain their identities and
    # the same conflict checks as any other placement.
    for (a, b), (c, d) in pairwise([(-1, -1), *anchors, (len(x.keys), len(y.keys))]):
        if a >= 0 and len(x.keys[a][0]) != len(y.keys[b][0]):
            refine(x, y, a, b, cuts, c, d)
            # A shared object can end at a different alignment boundary.
            # Keep its identical nonzero prefix if the rest is only padding.
            for src, dst, i, j in ((x, y, a, b), (y, x, b, a)):
                raw, sites = src.keys[i]
                larger, other_sites = dst.keys[j]
                if (len(raw) < len(larger) and any(raw) and sites == other_sites
                        and larger.startswith(raw) and not any(larger[len(raw):])):
                    carry_cut(dst, dst.points[j] + len(raw), cuts)
        if c == a + 1 or d == b + 1:
            continue
        bounded = a >= 0 and c < len(x.keys)
        xs, ys = x.keys[a+1:c], y.keys[b+1:d]
        if bounded and xs == ys:
            if unite(groups, x, y, zip(range(a+1, c), range(b+1, d)), "gap"):
                continue
        if bounded and min(len(xs), len(ys)) >= 3:
            keyed_records(groups, x, y, a, b, c, d)
            pointer_runs(groups, x, y, a, b, c, d)
        if bounded and len(xs[0][0]) != len(ys[0][0]):
            refine(x, y, a+1, b+1, cuts, c, d)
        matches = subsequence(xs, ys)
        for k, (s, t) in enumerate(matches):
            i, j = a+1+s, b+1+t
            if not x.strong[i]:
                continue
            if not bounded:
                # Open ends (including boot vs module) need distinctive
                # consecutive content. A single repeated constant cannot seed a run.
                key = x.keys[i]
                if not (x.counts[key] == y.counts[key] == 1 and any(key[0])):
                    continue
                if not any(0 <= k+h < len(matches) and matches[k+h] == (s+h, t+h)
                           and x.strong[i+h] and any(x.keys[i+h][0]) for h in (-1, 1)):
                    continue
            unite(groups, x, y, [(i, j)], "ordered")


def share(groups, programs):
    while True:
        before = len(groups.parent)
        sections = [Section(p, a, b) for p in programs for _, a, b in p.sections]
        propagate(groups, sections)
        # All pairs use the same snapshot of anchor order in this pass.
        # Every proposal still checks live group membership before merging.
        for s in sections:
            s.index = {groups.find(k): i for i, k in enumerate(s.places)}
        pairs = []
        for i, x in enumerate(sections):
            for j, y in enumerate(sections[:i]):
                if x.p.key == y.p.key:
                    continue
                mixed = x.p.key[0] != y.p.key[0] and x.p.key[1] != y.p.key[1]
                pairs.append((mixed, -len(x.index.keys() & y.index.keys()), i, j))
        cuts = defaultdict(set)
        for _, _, i, j in sorted(pairs):
            align(groups, sections[i], sections[j], cuts)
        for p, extra in cuts.items():
            p.blocks = {a: b for _, start, end in p.sections for a, b in pairwise(
                sorted(k for k in p.blocks.keys() | extra if start <= k < end) + [end])}
        if not cuts and before == len(groups.parent):
            return


def order(name):
    """The levels by number, the frontend, the boot: the first one names an object."""
    if not name.endswith(".REL"):
        return 1 << 16
    return module_order(name) or 1 << 15


def local_label(key):
    (version, name), at = key
    tag = module_tag(name) + "_" if name.endswith(".REL") else ""
    return f"D_{RELEASES[version].tag}{tag}{at:08X}"


def symbol_rank(program, symbol):
    """Prefer the name that the sources use, and the start of a range to the end of another."""
    at = program.symbols[symbol]
    used = any(name == symbol for name, _source, _kind in program.evidence.get(at, ()))
    return not used, symbol.lower().endswith("end"), symbol


def join_links(groups, programs, places):
    """Unite the places that a symbol, a source or a local name identifies."""
    for kinds in ({"symbol"}, {"source", "constant"}, {"name"}):
        candidates, ambiguous = defaultdict(list), set()
        for program in programs:
            for key, offsets in program.links.items():
                if key[0] not in kinds:
                    continue
                found = offsets & places(program)
                if len(found) > 1:
                    ambiguous.add(key)
                elif found:
                    candidates[key].append((program.key, next(iter(found))))
        groups.conflicts["ambiguous"] += len(ambiguous)
        for key, points in candidates.items():
            if key not in ambiguous:
                for point in points[1:]:
                    groups.join(points[0], point, key[0])


def share_votes(programs):
    """Give every place of an object the declarations of all its places."""
    groups, votes = Groups(), defaultdict(Counter)
    join_links(groups, programs, lambda program: program.starts)
    for program in programs:
        for at, found in program.votes.items():
            votes[groups.find((program.key, at))] += found
    for program in programs:
        program.votes = {at: votes[group] for at in program.starts
                         if (group := groups.find((program.key, at))) in votes}


def follow(first, other):
    """{start of a block: start of the same block in the first release}, for one program.

    Both releases link the same files in the same order.  So a later one has the blocks of the
    first at a distance that changes only where an object is longer, shorter, new or gone.  What
    a symbol, a source or a name identifies in both gives the distance.  Between two such places
    at one distance the blocks are those of the first release, also where the values differ: this
    replaces the blocks that `split` found there.  Where the distance changes, see `compare`.
    """
    found, blocks = {}, set()
    for (_, start, end), (_, begin, stop) in zip(first.sections, other.sections, strict=True):
        x, y = Section(first, start, end), Section(other, begin, stop)
        points = [(start, begin), *(point for point in shared_places(first, other)
                                    if start < point[0] < end and begin < point[1] < stop), (end, stop)]
        for (a, b), (c, d) in pairwise(points):
            if c - a == d - b:
                i, k = bisect_left(x.points, a), bisect_left(x.points, c)
                same = {at + b - a: at for at in x.points[i:k]}
                here = same.keys()
            else:
                same, here = compare(x, y, (a, b), (c, d))
            found |= same
            blocks |= here
    other.blocks = {a: b for _, start, end in other.sections for a, b in pairwise(
        sorted(at for at in blocks if start <= at < end) + [end])}
    return found


def shared_places(first, other):
    """[(address, address in the other release)] of what both identify, in the order of both."""
    points = defaultdict(set)
    for key, here in first.links.items():
        there = other.links.get(key, ())
        if len(here) == len(there) == 1:
            points[next(iter(here))] |= there
    points = sorted((at, *there) for at, there in points.items()
                    if len(there) == 1 and at in first.blocks)
    order = subsequence([at for _, at in points], sorted(at for _, at in points))
    return [points[i] for i, _ in order]


def compare(x, y, left, right):
    """The same blocks between two places of both releases whose distance differs.

    Returns ({start in the second section: start in the first}, every start in the second).
    From both ends the blocks with equal content follow the first release; they stop behind a
    block that is not zero, because zeros are equal anywhere.  The others keep the starts that
    `split` found, and `same_blocks` compares them.
    """
    (a, b), (c, d) = left, right
    ours = x.points[bisect_left(x.points, a):bisect_left(x.points, c)] + [c]
    low, high, top = 1, len(ours) - 1, b + 1         # the first block can be shorter here
    for i in range(1, len(ours) - 1):
        start, end = ours[i] + b - a, ours[i + 1] + b - a
        if end > d or x.signature(ours[i], ours[i + 1]) != y.signature(start, end):
            break
        if any(x.p.content(ours[i], ours[i + 1])):
            low, top = i + 1, end
    for i in range(len(ours) - 2, low - 1, -1):
        start, end = ours[i] + d - c, ours[i + 1] + d - c
        if start < top or x.signature(ours[i], ours[i + 1]) != y.signature(start, end):
            break
        if any(x.p.content(ours[i], ours[i + 1])):
            high = i
    found = {at + b - a: at for at in ours[:low]} | {at + d - c: at for at in ours[high:-1]}
    bottom = ours[high] + d - c
    theirs = [at for at in y.points if top <= at < bottom] + [bottom]
    found |= {theirs[j]: ours[low + i] for i, j in same_blocks(
        [x.signature(*pair) for pair in pairwise(ours[low:high + 1])],
        [y.signature(*pair) for pair in pairwise(theirs)])}
    return found, found.keys() | set(theirs[:-1])


def same_blocks(ours, theirs):
    """Pairs of the same blocks among those between two places of both releases: [(index, index)].

    Equal content in the same order comes first.  Between two such blocks, those of one size with
    addresses at the same offsets are the same objects if both releases have as many of them.  Then
    one block that is left at a place in both releases is one object of another length.
    """
    def shape(key):
        raw, sites = key
        return len(raw), tuple((offset, kind[0]) for offset, kind in sites)

    def common(left, right, key):
        """The places of the keys that both have equally often."""
        left, right = [key(item) for item in left], [key(item) for item in right]
        counts, others = Counter(left), Counter(right)
        return ([i for i, item in enumerate(left) if counts[item] == others[item]], left,
                [j for j, item in enumerate(right) if counts[item] == others[item]], right)

    def equal(left, right):
        x, left, y, right = common(left, right, lambda item: item)
        return [(x[i], y[j]) for i, j in subsequence([left[i] for i in x], [right[j] for j in y])]

    def alike(left, right):
        x, left, y, right = common(left, right, shape)
        return list(zip(x, y)) if [left[i] for i in x] == [right[j] for j in y] else []

    def alone(left, right):
        return [(0, 0)] if len(left) == len(right) == 1 else []

    found = []
    for rule in (equal, alike, alone):
        found += [(a + 1 + i, b + 1 + j) for (a, b), (c, d) in pairwise(
            [(-1, -1), *sorted(found), (len(ours), len(theirs))])
            for i, j in rule(ours[a + 1:c], theirs[b + 1:d])]
    return sorted(found)


def identify(programs, taken=()):
    """{(program, address): label} of every block.

    A block that follows one of the USA release has its label.  `taken` holds the other labels.
    """
    groups = Groups(*traits(programs))
    same = defaultdict(list)
    for program in programs:
        for at, label in program.known.items():
            groups.known[program.key, at] = label
            same[label].append((program.key, at))
    for places in same.values():
        for place in places[1:]:
            groups.join(places[0], place, "symbol")
    join_links(groups, programs, lambda program: program.blocks.keys())
    share(groups, programs)
    return name_groups(groups, programs, taken), groups.conflicts


def traits(programs):
    """The symbols of every block that has any, and the owners of every block that is no text.

    The owners are the functions with a symbol that name the block.  Without one they are the
    blocks that point to it: the symbol of such a block, or its own owners.  The table of a
    level points to the objects of every class, so it owns none.
    """
    symbols, owners = defaultdict(frozenset), {}
    for program in programs:
        program.index_users()
        starts, holders = sorted(program.blocks), defaultdict(set)
        for symbol, at in program.symbols.items():
            if at in program.blocks:
                symbols[program.key, at] |= {symbol}
        for site, target in program.targets.items():
            if program.contains(site) and target in program.blocks:
                holders[target].add(starts[bisect_right(starts, site) - 1])

        def owner(at, seen=()):
            if at in program.sources:
                return program.users[at]        # empty if only functions without a symbol use it
            found = set()
            for holder in holders[at] - {at, *seen}:
                names = symbols.get((program.key, holder), ())
                if not any(name.endswith("_s_mobyTable") for name in names):
                    found |= names or owner(holder, (*seen, at))
            return frozenset(found)

        for at, end in program.blocks.items():
            if not program.text(at, end) and (found := owner(at)):
                owners[program.key, at] = found
    return dict(symbols), owners


def name_groups(groups, programs, taken=()):
    """The label of the USA release, the symbol of the disc, or the first place of the object."""
    names, symbols, taken = {}, defaultdict(list), set(taken)
    releases = list(RELEASES)
    for program in sorted(programs, key=lambda item: (releases.index(item.key[0]),
                                                      order(item.key[1]))):
        for symbol, at in program.symbols.items():
            if at in program.blocks:
                symbols[groups.find((program.key, at))].append((symbol_rank(program, symbol), symbol))
        for at in program.blocks:
            names.setdefault(groups.find((program.key, at)), local_label((program.key, at)))
    labels = {}
    for group, label in names.items():
        if group in groups.known:
            labels[group] = groups.known[group]
            continue
        for _rank, symbol in sorted(set(symbols[group])):
            if symbol not in taken and LABEL.fullmatch(symbol):
                label = symbol
                break
        if label in taken:
            raise ValueError(f"{label}: a label for two objects")
        taken.add(label)
        labels[group] = label
    return {(program.key, at): labels[groups.find((program.key, at))]
            for program in programs for at in program.blocks}


# --------------------------------------------------------------------------
# The tables
# --------------------------------------------------------------------------

def generate(releases, objects, own_objects=None, jobs=4):
    programs = []
    for version in releases:
        found, missing, problems = read_programs(version, objects, own_objects, jobs)
        programs += found
        for problem in problems[:20]:
            print(problem)
        print(f"{version}: {len(missing)} sources without a usable object:", *missing[:8])
    write(programs, *label_blocks(programs))


def label_blocks(programs):
    """({(program, address): label}, number of refused unions by reason).

    The first release is labelled alone.  A later one follows it: it can only add labels.
    """
    labels, conflicts, first = {}, Counter(), {}
    for version in dict.fromkeys(program.key[0] for program in programs):
        found = [program for program in programs if program.key[0] == version]
        share_votes(found)
        for program in found:
            program.split()
            # The boot program has another name in each release.
            if usa := first.get(order(program.key[1])):
                program.known = {at: labels[usa.key, home] for at, home in follow(usa, program).items()}
        here, refused = identify(found, set(labels.values()))
        labels |= here
        conflicts += refused
        first = first or {order(program.key[1]): program for program in found}
    return labels, conflicts


def write(programs, labels, conflicts):
    outputs = {}
    for version in dict.fromkeys(program.key[0] for program in programs):
        for path, scope in tables(version):
            outputs[path] = table = [HEADER]
            for name, sections in scope.items():
                program, = [item for item in programs if item.key == (version, name)]
                if program.sections != sections:
                    raise ValueError(f"{name}: other data bounds: {program.sections}")
                table += [f"{name}\t0x{start:08X}\t{end - start}\t{labels[program.key, start]}"
                          for start, end in program.blocks.items()]
                facts = ROOT / "build/data/places" / version / (name + ".json")
                outputs[facts] = json.dumps(private_facts(program), indent=1) + "\n"
            validate(table, scope)
            outputs[path] = "\n".join(table) + "\n"
    counts = Counter(labels.values())
    print(f"{len(counts)} labels, by number of programs:", *(
        f"{number}:{count}" for number, count in sorted(Counter(counts.values()).items())))
    print("refused unions", dict(conflicts))
    outputs.update(reviewed_tables(outputs))
    for path, content in outputs.items():
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8", newline="\n")


def private_facts(program):
    """What tools/data_in_c.py and a reader need to know about the addresses of a program."""
    def places(values):
        return {f"0x{at:08X}": sorted(found) for at, found in sorted(values.items())}

    symbols = defaultdict(list)
    for symbol, at in program.symbols.items():
        if program.contains(at):
            symbols[at].append(symbol)
    named = symbols.keys() | program.evidence.keys() | program.constants.keys()
    print(f"{program.key[1]:12s} {len(program.blocks):6d} blocks "
          f"{sum(end - start for start, end in program.blocks.items()):8d} bytes, "
          f"{sum(start not in named for start in program.blocks):5d} blocks without a name")
    return {"sections": program.sections, "evidence": places(program.evidence),
            "constants": places(program.constants), "symbols": places(symbols),
            "pointers": {f"0x{site:08X}": f"0x{target:08X}"
                         for site, target in sorted(program.targets.items())}}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--objects", type=Path, help="the directory that tools/build.py --out wrote")
    mode.add_argument("--check", action="store_true", help="check the public tables without the disc")
    mode.add_argument("--join", action="store_true", help="apply cuts and joins to the public tables")
    parser.add_argument("--own-objects", type=Path,
                        help="the objects of tools/build.py --version pal --out")
    parser.add_argument("--version", choices=RELEASES,
                        help="up to this release (default: the last one, which needs --own-objects)")
    parser.add_argument("--jobs", type=int, default=4)
    args = parser.parse_args(argv)
    if args.objects:
        releases = list(RELEASES)
        releases = releases[:releases.index(args.version or releases[-1]) + 1]
        if len(releases) > 1 and not args.own_objects:
            parser.error("the European release needs --own-objects (or choose --version us)")
        generate(releases, args.objects, args.own_objects, args.jobs)
        return 0
    for path, text in reviewed_tables().items():
        if args.join:
            path.write_text(text, encoding="utf-8", newline="\n")
        elif path.read_text(encoding="utf-8") != text:
            raise ValueError(f"{path}: stale data joins, run --join")
    print("All data sections covered exactly once.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
