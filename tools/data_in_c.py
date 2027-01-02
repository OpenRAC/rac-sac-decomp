#!/usr/bin/env python3
"""Describe initialised data in C and compare the compiled objects with the disc.

Each label of the ``data_blocks.tsv`` tables (tools/data_places.py) has one array definition
under ``src/data/``: a name, a type and a comment, and no value.  ``verify`` writes the values
from the contributor's own disc as include files under ``build/``, compiles every program's
definitions with the compiler of the game and compares each byte with the disc.  One definition
serves every program of both releases that has the object.

Adapted from ``OpenRAC/rac5-sm-decomp`` (GPL-3.0); see ``THIRD_PARTY_NOTICES.md`` and
``docs/contributing/data-in-c.md``.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import math
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path
from typing import NamedTuple

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import elf  # noqa: E402
import rel  # noqa: E402
import versions  # noqa: E402
from function_units import c_identifier  # noqa: E402
from level_names import MODULE_DIRS, SHARED  # noqa: E402

TABLE = "config/data_in_c.tsv"
PROGRESS = "progress/data.tsv"
TOOLCHAIN = "config/toolchain.json"
PROFILE = "prodg2953-data"
IDENT = r"[A-Za-z_][A-Za-z_0-9$]*"      # the compiler takes the $ of the retail symbols
LABEL = r"[A-Za-z_][A-Za-z_0-9$.]*"     # a symbol of the disc may hold a dot, too
ADDRESS = re.compile(r"D_(?:(?:FE|L\d\d|PAL)_)*[0-9A-F]{8}")
BOOT_SECTIONS = (".data", ".rodata", ".gcc_except_table")
FILE_LIMIT = 400        # blocks in one source
TOPIC_LIMIT = 8         # a smaller topic joins the one of its first word
VERBS = frozenset("""add alloc apply begin build calc check clear copy create destroy do draw dump end
find free get handle has init is load log main make on play print process push query read render reset
run set start stop test uninit update write""".split())
KEYWORDS = set("""auto break case char const continue default do double else enum extern float
for goto if int long register return short signed sizeof static struct switch typedef union
unsigned void volatile while asm inline restrict typeof __asm__ __attribute__ __typeof__""".split())
SCALARS = {"s8": "b", "u8": "B", "char": "b", "s16": "h", "u16": "H",
           "s32": "i", "u32": "I", "s64": "q", "u64": "Q", "f32": "f"}
BUILTINS = {"signed char": "s8", "unsigned char": "u8", "short": "s16",
            "unsigned short": "u16", "int": "s32", "unsigned": "u32",
            "unsigned int": "u32", "float": "f32", "signed int": "s32",
            "long": "s64", "unsigned long": "u64"}
PREAMBLE = """typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long s64;
typedef unsigned long u64;
typedef float f32;
"""


class Place(NamedTuple):
    version: str
    program: str
    offset: int
    size: int


class Block(NamedTuple):
    label: str
    kind: str
    source: str
    name: str


def rows(path):
    with path.open(encoding="utf-8") as stream:
        for line in stream:
            if line.strip() and not line.startswith("#"):
                yield line.rstrip("\n").split("\t")


def save(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    data = text.encode("utf-8")
    if not path.exists() or path.read_bytes() != data:
        path.write_bytes(data)


def number(value):
    return int(value, 16) if isinstance(value, str) and value.startswith("0x") else int(value)


def folder(program):
    return MODULE_DIRS.get(program, "boot")


def config(version):
    return ROOT / ("config" if versions.get(version).primary else f"config/versions/{version}")


def measured():
    """The releases whose placement tables are here."""
    return [v.key for v in versions.VERSIONS if (config(v.key) / "levels/data_blocks.tsv").exists()]


def placements():
    result = defaultdict(list)
    ends = {}
    for version in measured():
        for area in ("levels", "boot"):
            path = config(version) / area / "data_blocks.tsv"
            for program, offset, size, label in rows(path):
                if program == "program":
                    continue
                allowed = MODULE_DIRS if area == "levels" else (versions.get(version).exe,)
                if program not in allowed or not re.fullmatch(LABEL, label):
                    raise ValueError(f"{path}: invalid program or label {program} {label}")
                p = Place(version, program, int(offset, 16), int(size))
                key = version, program
                if p.size <= 0 or p.offset < ends.get(key, 0):
                    raise ValueError(f"overlap or invalid size at {p}")
                ends[key] = p.offset + p.size
                if any(q[:2] == key for q in result[label]):
                    raise ValueError(f"duplicate {label} in {program}")
                result[label].append(p)
    if not result:
        raise ValueError("empty placement tables")
    return result


def joined():
    """The labels that stand inside a joined block: data_places.py keeps them as comments."""
    return {part.partition(":")[2] for version in measured() for area in ("levels", "boot")
            for line in (config(version) / area / "data_blocks.tsv").read_text(encoding="utf-8").splitlines()
            if line.startswith("# interior\t") for part in line.split()[2:]}


def program_path(version, program):
    v = versions.get(version)
    base = ROOT / "baserom" / v.key
    return base / (v.exe if folder(program) == "boot" else "BIN/" + program)


def sections_and_image(version, program):
    boot = folder(program) == "boot"
    key = "boot" if boot else "BIN/" + program
    path = program_path(version, program)
    image = path.read_bytes()
    pins = ROOT / "config/versions" / version / "programs.tsv"
    expected, = [r[-1] for r in rows(pins) if r[:2] == [key, "-"]]
    if hashlib.sha1(image).hexdigest() != expected:
        raise ValueError(f"{path}: disc hash mismatch")
    if boot:
        sections = []
        for s in elf.inspect_elf(path)["sections"]:
            if s["name"] in BOOT_SECTIONS:
                start = number(s["virtual_address"])
                sections.append((s["name"], start, start + s["size"], s["file_offset"]))
        return sections, image
    return [(".data", 0, struct.unpack_from("<I", image, 4)[0], 0)], image


def read_program(version, program, places):
    sections, image = sections_and_image(version, program)
    for p in places:
        for name, start, end, at in sections:
            if start <= p.offset and p.offset + p.size <= end:
                pos = at + p.offset - start
                data = image[pos:pos + p.size]
                if len(data) == p.size:
                    yield p, name, data
                    break
        else:
            raise ValueError(f"outside initialised data: {p}")


def programs(groups):
    result = defaultdict(dict)
    for label, places in groups.items():
        for p in places:
            result[p[:2]][p] = label
    return result


def inputs(groups, evidence=False, partial=False):
    """The bytes of each block, and what the sources say about it.

    With `partial`, a release without a dump here is left out.
    """
    data, uses = {}, defaultdict(list)
    for (version, program), places in programs(groups).items():
        if partial and not program_path(version, program).exists():
            continue
        data.update((p, raw) for p, _, raw in read_program(version, program, places))
        if evidence:
            path = ROOT / "build/data/places" / version / (program + ".json")
            info = json.loads(path.read_text(encoding="utf-8"))
            declarations = {number(k): v for k, v in info["evidence"].items()}
            # Strings, numbers and switch tables of a source have no declaration.
            constants = {number(k): v for k, v in info.get("constants", {}).items()}
            for p, label in places.items():
                uses[label].extend(declarations.get(p.offset, ()))
                uses[label].extend(("", path, "") for path, *_ in constants.get(p.offset, ()))
    return data, uses


@dataclass(frozen=True)
class Layout:
    size: int
    align: int
    scalar: str = ""
    fields: tuple = ()
    pointer: str = ""

    def literal(self, raw, start):
        if self.scalar:
            value, = struct.unpack_from("<" + SCALARS[self.scalar], raw, start)
            if self.scalar == "f32":
                if not sensible(value):
                    raise ValueError("unsuitable float")
                text = format(value, ".9g")
                return text + ("f" if "." in text or "e" in text else ".0f")
            if self.scalar == "u32":
                cast = f"({self.pointer})" if self.pointer else ""
                return f"{cast}0x{value:X}U"
            if self.scalar in ("s64", "u64"):
                return f"({self.scalar})0x{value & 0xFFFFFFFFFFFFFFFF:X}UL"
            return "0x80000000" if value == -2147483648 else str(value)
        return "{" + ", ".join(field.literal(raw, start + at) for at, field in self.fields) + "}"

    def fits(self, p, raw=None):
        if p.offset % self.align or p.size % self.size:
            return False
        if raw is None:
            return True
        if self.scalar:
            return self.scalar != "f32" or all(sensible(x) for x, in struct.iter_unpack("<f", raw))
        # Implicit C padding must reproduce zeros, including nested tail padding.
        for base in range(0, p.size, self.size):
            end = base
            for at, field in self.fields:
                pos = base + at
                if any(raw[end:pos]) or not field.fits(Place("", "", pos, field.size),
                                                       raw[pos:pos + field.size]):
                    return False
                end = pos + field.size
            if any(raw[end:base + self.size]):
                return False
        return True


LARGEST, = struct.unpack("<f", b"\xff\xff\x7f\x7f")     # code uses it for "no limit"


def sensible(x):
    """Whether a float is one that code uses.  The float nearest to 1e30 is a little larger."""
    return math.isfinite(x) and (x == 0 or 1e-30 <= abs(x) <= 1.0000001e30 or abs(x) == LARGEST)


def align(n, boundary):
    return (n + boundary - 1) // boundary * boundary


def layouts():
    """Read the plain EE struct declarations and emit them in dependency order.

    A record waits for the records that it holds.  It does not wait for the target of a pointer:
    every name is declared before the first definition.
    """
    types = {k: Layout(struct.calcsize("<" + fmt), struct.calcsize("<" + fmt), k)
             for k, fmt in SCALARS.items()}
    pending = {}
    known = set(types) | {"void"}
    declared, definitions = "", ""
    for path in sorted((ROOT / "include/data").glob("*.h")):
        text = re.sub(r"/\*.*?\*/|//[^\n]*", "", path.read_text(encoding="utf-8"), flags=re.S)
        text = re.sub(r"^\s*#.*$", "", text, flags=re.M)
        pattern = rf"(typedef\s+)?struct\s*({IDENT})?\s*\{{([^{{}}]*)\}}\s*({IDENT})?\s*;"
        for m in re.finditer(pattern, text):
            typedef, tag, body, alias = m.groups()
            name = alias if typedef else "struct " + (tag or "")
            if not name or name in pending or name in types:
                raise ValueError(f"{path}: invalid or duplicate type {name}")
            tag = tag or alias
            if f"struct {tag}" in known:
                raise ValueError(f"{path}: duplicate struct tag {tag}")
            known.update((name, f"struct {tag}"))
            if typedef:
                declared += f"typedef struct {tag} {alias};\n"
            pending[name] = (tag, body)
        if re.sub(pattern, "", text).strip():
            raise ValueError(f"{path}: unsupported declaration")
    while pending:
        before = len(pending)
        for name, (tag, body) in list(pending.items()):
            size, alignment, fields = 0, 1, []
            for item in body.strip().rstrip(";").split(";"):
                match = re.fullmatch(rf"(.+?[\s*])({IDENT})((?:\s*\[\s*\d+\s*\])*)", item.strip(), re.S)
                if not match:
                    raise ValueError(f"{name}: unsupported field {item}")
                base, _, dims = match.groups()
                kind = scalar_type(base) or base.strip()
                target = " ".join(re.sub(r"\*|\bconst\b", " ", base).split())
                if target not in known and not scalar_type(target):
                    raise ValueError(f"unknown field type {target} in {name}")
                if kind not in types:
                    break
                field = Layout(4, 4, "u32", pointer=base.strip()) if "*" in base else types[kind]
                for n in reversed(list(map(int, re.findall(r"\d+", dims)))):
                    if not 0 < n * field.size <= 16_777_216:
                        raise ValueError(f"{name}: invalid array extent")
                    field = Layout(n * field.size, field.align, fields=tuple(
                        (i * field.size, field) for i in range(n)))
                alignment = max(alignment, field.align)
                size = align(size, field.align)
                fields.append((size, field))
                size += field.size
            else:
                types[name] = Layout(align(size, alignment), alignment, fields=tuple(fields))
                types["struct " + tag] = types[name]
                definitions += f"struct {tag} {{{body}}};\n"
                del pending[name]
        if len(pending) == before:
            raise ValueError(f"recursive field type in {list(pending)}")
    return types, PREAMBLE + declared + definitions


def scalar_type(text):
    if "*" in text:
        return "u32"
    text = re.sub(r"\b(?:extern|static|const|volatile|register)\b|\[[^]]*\]", "", text)
    text = " ".join(text.split())
    return text if text in SCALARS else BUILTINS.get(text)


TEXT = re.compile(rb"(?:[\t\n\r -~]{3,}\x00+)+|[!-~]{2}\x00{6}")


def decimal(x):
    """Whether a float is one that people write: zero, or a few digits of a usual size."""
    return x == 0 or 1e-5 <= abs(x) <= 1e7 and struct.pack("<f", float(f"{x:.6g}")) == struct.pack("<f", x)


def infer(places, uses, data, types, holds_address=False):
    """The element type: the one that the code declares, else text, else floats, else the widest
    unsigned scalar.  A word that holds an address can look like text or like a number."""
    declared = {scalar_type(t) for _, _, t in uses}
    declared.discard(None)
    strings = not holds_address and all(TEXT.fullmatch(data[p]) for p in places)
    candidates = list(declared) if len(declared) == 1 else []
    if strings:
        candidates.append("char")
    elif not holds_address and all(
            p.offset % 4 == p.size % 4 == 0 and any(data[p])
            and all(decimal(x) for x, in struct.iter_unpack("<f", data[p])) for p in places):
        candidates.append("f32")
    for kind in candidates + ["u32", "u16", "u8"]:
        if kind == "char" and not strings:
            continue
        if all(types[kind].fits(p, data[p]) for p in places):
            return kind


def catalog():
    result = {}
    for row in rows(ROOT / TABLE):
        block = Block(*row)
        if block.label in result:
            raise ValueError(f"duplicate row {block.label}")
        result[block.label] = block
    return result


def validate(blocks, groups, types, data=None):
    if blocks.keys() != groups.keys():
        raise ValueError(f"labels differ: {sorted(blocks.keys() ^ groups.keys())[:5]}")
    names = set(KEYWORDS) | set(types)
    files = Counter()
    for label, block in blocks.items():
        if not re.fullmatch(IDENT, block.name) or block.name in names or (
                block.name in groups and block.name != label):
            raise ValueError(f"invalid or taken name: {block.name}")
        names.add(block.name)
        if not re.fullmatch(r"src/data/[a-z0-9_]+/[a-z0-9_]+\.c", block.source):
            raise ValueError(f"invalid source path {block.source}")
        homes = {folder(p.program) for p in groups[label]}
        expected = next(iter(homes)) if len(homes) == 1 else SHARED
        if block.source.split("/")[2] != expected:
            raise ValueError(f"{label} belongs in src/data/{expected}/")
        files[block.source] += 1
        if files[block.source] > FILE_LIMIT:
            raise ValueError(f"too many blocks in {block.source}")
        for p in groups[label]:
            if block.kind not in types or not types[block.kind].fits(p, data.get(p) if data else None):
                raise ValueError(f"{label}: {block.kind} does not fit {p}")


def include_files(labels):
    """Label -> include file.  Labels that differ in case alone get a hash: Windows has one file for both."""
    alike = Counter(label.lower() for label in labels)
    return {label: f"{label}.inc" if alike[label.lower()] == 1 else
            f"{label}_{hashlib.sha1(label.encode()).hexdigest()[:8]}.inc" for label in labels}


def included_label(name):
    """The label of an include file (without .inc)."""
    label, _, digits = name.rpartition("_")
    return label if label and hashlib.sha1(label.encode()).hexdigest()[:8] == digits else name


def declaration(block, places, types, zero, include):
    counts = {p.size // types[block.kind].size for p in places}
    extent = str(next(iter(counts))) if len(counts) == 1 else ""
    head = f"{block.kind} {block.name}[{extent}] = "
    if zero:
        # A shared zero array with a different size per program needs a private bound.
        if not extent:
            head = f"{block.kind} {block.name}[SIZE_{block.name}] = "
        return head + "{0}; /* " + block.label + " */"
    return head + '{\n#include "data_inc/' + include + '"\n};'


def check_note(note):
    if (re.search(r"(?<![A-Za-z_])\d|0[xX]|[A-Fa-f0-9]{8}", note)
            or "\\" in note or "??" in note or "\0" in note):
        raise ValueError("use words only in data comments")


DEFINITION = re.compile(
    rf"((?:struct )?{IDENT}) ({IDENT})\[(?:\d*|SIZE_{IDENT})\] = "
    rf'(?:\{{\n#include "data_inc/({LABEL})\.inc"\n\}};|\{{0\}}; /\* ({LABEL}) \*/)')
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
SPACE = re.compile(r"\s*")


def sources():
    """Read only the two public definition forms. Preserve leading comments by label."""
    blocks, notes, zeros, definitions = {}, {}, set(), {}
    for path in sorted((ROOT / "src/data").rglob("*")):
        if path.is_dir():
            continue
        source = path.relative_to(ROOT).as_posix()
        if path.suffix != ".c":
            raise ValueError(f"unexpected data file {source}")
        text = path.read_text(encoding="utf-8").strip()
        pos = 0
        while True:
            start = pos
            while m := COMMENT.match(text, pos):
                check_note(m.group())
                pos = SPACE.match(text, m.end()).end()
            match = DEFINITION.match(text, pos)
            if not match:
                raise ValueError(f"{source}: unexpected data source at character {pos}")
            kind, name, include, zero = match.groups()
            label = included_label(include) if include else zero
            if label in blocks:
                raise ValueError(f"duplicate definition {label}")
            blocks[label] = Block(label, kind, source, name)
            notes[label] = text[start:pos].strip()
            definitions[label] = match.group()
            if zero:
                zeros.add(label)
            pos = SPACE.match(text, match.end()).end()
            while "\n" not in text[match.end():pos] and (tail := COMMENT.match(text, pos)):
                check_note(tail.group())
                notes[label] = (notes[label] + "\n" + tail.group()).strip()
                pos = SPACE.match(text, tail.end()).end()
            if pos == len(text):
                break
    return blocks, notes, zeros, definitions


def check(groups, types):
    blocks = catalog()
    validate(blocks, groups, types)
    found, _, zeros, definitions = sources()
    if found != blocks:
        raise ValueError("data catalogue and source definitions disagree")
    files = include_files(groups)
    for label, block in blocks.items():
        if declaration(block, groups[label], types, label in zeros, files[label]) != definitions[label]:
            raise ValueError(f"wrong extent or include file for {label}")
    return blocks, definitions, zeros


def write(blocks, groups, types, notes, zeros):
    validate(blocks, groups, types)
    files, includes = defaultdict(list), include_files(groups)
    table = ["# label\ttype\tsource file\tname"]
    for label, block in sorted(blocks.items()):
        table.append("\t".join(block))
        note = notes.get(label, "")
        body = declaration(block, groups[label], types, label in zeros, includes[label])
        files[block.source].append((note + "\n" if note else "") + body)
    old = {p.relative_to(ROOT).as_posix() for p in (ROOT / "src/data").rglob("*.c")}
    if old - files.keys():
        raise ValueError("move obsolete source files out of src/data before rewriting")
    for source, items in files.items():
        save(ROOT / source, "\n\n".join(items) + "\n")
    save(ROOT / TABLE, "\n".join(table) + "\n")


def owner(symbol, function=False):
    """The class or the family that a symbol of the game names, or "" for a name made from an address."""
    if ADDRESS.fullmatch(symbol) or re.match(r"(?:func|frag)_(?:PAL_)?(?:FE_|L\d\d_)?[0-9A-F]{6,8}", symbol):
        return ""
    if m := re.match(r"_GLOBAL_\$[ID]\$.*?([A-Za-z_0-9]+)\.?_?cpp", symbol):
        return m[1].split("_")[-1]
    inner = re.match(r"_(?:vt\$)?(?:Q\d)?(\d+)", symbol)
    if inner:                                   # a virtual table, a member or a variable in a function
        symbol = symbol[inner.end():]
        name, rest = symbol[:int(inner[1])], symbol[int(inner[1]):]
        if "__" not in name.strip("_"):
            return name.split("_")[0] or name
        symbol, function = name if not rest or rest[0] in "$." else symbol, True
    name, _, signature = symbol.partition("__")
    if member := re.match(r"(?:Q\d)?(\d+)([A-Za-z_]\w*)", signature):
        return member[2][:int(member[1])].split("_")[0]
    name = re.sub(r"^(?:[gGs]_)?(?:p|n|b|f)?(?=[A-Z])|^[gGs]_", "", name)   # g_pClankPlayer, s_index
    if function and "_" not in name.strip("_"):
        word = topic_name(name).split("_")[0]   # agxVertexBufferSet: the library agx, but not a verb
        return "" if word in VERBS or len(word) < 3 else word
    return name.split("_")[0]


def topic_name(text):
    """AglShaderMgr -> agl_shader_mgr."""
    text = re.sub(r"([a-z0-9])([A-Z])|([A-Z])(?=[A-Z][a-z])", lambda m: (m[1] or m[3]) + "_" + (m[2] or ""), text)
    return re.sub("[^a-z0-9]+", "_", text.lower()).strip("_")[:50]


def pointers(groups, data):
    """Label -> labels of the blocks that hold its address, and the labels that hold any address."""
    result, holding = defaultdict(Counter), set()
    for (version, program), places in programs(groups).items():
        starts = {p.offset: label for p, label in places.items()}
        sites = None                            # the boot executable keeps no relocation
        if folder(program) != "boot":
            image = program_path(version, program).read_bytes()
            fields = rel.HEADER.unpack_from(image)
            sites = {r.site for r in rel.iter_packed_relocations(image, fields[13], fields[1]) if r.kind == 3}
            named = (rel.unpack_relocation(image, fields[1] + i * rel.RELOCATION.size) for i in range(fields[2]))
            sites.update(site for site, kind, _, _ in named if kind == 2)
        for p, label in places.items():
            for at in range(-p.offset % 4, p.size - 3, 4):
                if sites is None or p.offset + at in sites:
                    target = starts.get(struct.unpack_from("<I", data[p], at)[0])
                    if sites or target:
                        holding.add(label)
                    if target and target != label:
                        result[target][label] += 1
    return result, holding


def topics(groups, uses, holders=None):
    """A subject for each block, from its own symbol, the code that names it, the blocks that
    hold its address, or its neighbours.

    The linker keeps the data of one source file together: a block without a clue of its own
    between two blocks of the same subject belongs to it.
    """
    def choose(votes):
        votes.pop("", None)
        return min(votes, key=lambda t: (-votes[t], t)) if votes else ""

    known = {}
    for label in groups:
        known[label] = topic_name(owner(label)) or choose(Counter(
            topic_name(owner(Path(path).stem, True)) for _, path, _ in uses[label]))
    for _ in range(4):                          # a string of a table of a record
        found = {label: choose(Counter(known[x] for x in names))
                 for label, names in (holders or {}).items() if not known[label]}
        known.update(found)
    near = defaultdict(Counter)
    for places in programs(groups).values():
        before, waiting = "", []
        for label in (places[p] for p in sorted(places)):
            if not known[label]:
                waiting.append(label)
                continue
            if before == known[label]:
                for item in waiting:
                    near[item][before] += 1
            before, waiting = known[label], []
    known.update({label: choose(votes) for label, votes in near.items()})
    return known


def home_of(places):
    homes = {folder(p.program) for p in places}
    return next(iter(homes)) if len(homes) == 1 else SHARED


def topic_files(groups, uses, holders=None):
    """Source stem of each block.  A small subject joins its first word, then the rest of the folder."""
    known = topics(groups, uses, holders)
    homes = {label: home_of(places) for label, places in groups.items()}
    counts = Counter((homes[x], known[x]) for x in groups)
    words, rest = Counter(), {}
    for label in groups:
        key = homes[label], known[label]
        if counts[key] < TOPIC_LIMIT:
            words[homes[label], known[label].split("_")[0]] += 1
            kind = ("moby_types" if label.endswith("_typeInfo") else
                    "virtual_tables" if label.startswith("_vt$") else "various")
            rest[key] = min(rest.get(key, kind), kind, key=("moby_types", "virtual_tables", "various").index)
    result = {}
    for label, subject in known.items():
        home = homes[label]
        if subject and counts[home, subject] < TOPIC_LIMIT:
            word = subject.split("_")[0]
            large = counts[home, word] if counts[home, word] >= TOPIC_LIMIT else 0
            subject = word if large + words[home, word] >= TOPIC_LIMIT else rest[home, subject]
        result[label] = f"src/data/{home}/{subject or 'unnamed'}"
    return result


def split(groups, types):
    data, uses = inputs(groups, True)
    holders, holding = pointers(groups, data)
    stems = topic_files(groups, uses, holders)
    blocks = catalog() if (ROOT / TABLE).exists() else {}
    found, notes, _, _ = sources()
    # A reviewed join makes one definition of several: the first one stays, with a type that fits.
    gone = (found.keys() | blocks.keys()) - groups.keys()
    if gone - joined():
        raise ValueError(f"source labels missing from placements: {sorted(gone - joined())[:5]}")
    emptied = {b.source for b in found.values()}
    for label in gone:
        blocks.pop(label, None)
        found.pop(label, None)
    counts = Counter(b.source for b in {**found, **blocks}.values())
    taken = {b.name for b in [*blocks.values(), *found.values()]} | set(KEYWORDS) | set(types)
    zeros = set()
    for label, places in sorted(groups.items()):
        if all(not any(data[p]) for p in places):
            zeros.add(label)
        kind = infer(places, uses[label], data, types, label in holding)
        # A symbol of the disc is the name; a character that C refuses becomes an underscore.
        name = c_identifier(label)
        if label in blocks or label in found:
            left = blocks.get(label, found.get(label))
            right = found.get(label, left)
            merged = []
            for a, b, default in zip(left, right, (label, kind, None, name)):
                if a != b and default not in (a, b):
                    raise ValueError(f"conflicting edits for {label}: {a}, {b}")
                merged.append(b if a == default else a)
            blocks[label] = Block(*merged)
            if gone and not all(types[merged[1]].fits(p, data[p]) for p in places):
                blocks[label] = blocks[label]._replace(kind=kind)
            continue
        while name in taken or (name in groups and name != label):
            name += "_data"
        taken.add(name)
        stem = stems[label]
        source = stem + ".c"
        index = 1
        while counts[source] >= FILE_LIMIT:
            index += 1
            source = f"{stem}_{index}.c"
        counts[source] += 1
        blocks[label] = Block(label, kind, source, name)
    validate(blocks, groups, types, data)
    for source in emptied - {b.source for b in blocks.values()} if gone else ():
        (ROOT / source).unlink()
    write(blocks, groups, types, notes, zeros)


def edit(args, groups, types):
    found, notes, zeros, _ = sources()
    blocks = catalog()
    if found.keys() != blocks.keys():
        raise ValueError("run split to reconcile missing labels")
    if args.command == "set":
        check(groups, types)
        if not args.labels or not (args.type or args.name or args.comment):
            raise ValueError("set needs labels and a change")
        if args.comment:
            check_note(args.comment)
            if any(x in args.comment for x in ("*/", "/*", "\n", "\r")):
                raise ValueError("invalid comment")
        for label in args.labels:
            b = blocks[label]
            blocks[label] = b._replace(kind=args.type or b.kind, name=args.name or b.name)
            if args.comment:
                notes[label] = (notes[label] + "\n/* " + args.comment + " */").strip()
        selected = {k: groups[k] for k in args.labels}
        data, _ = inputs(selected, partial=True)
        validate({k: blocks[k] for k in selected}, selected, types, data)
    write(blocks, groups, types, notes, zeros)


def compiler(args):
    """The commands of the three tools, after a check of their pinned hashes."""
    profile, = [p for p in json.loads((ROOT / TOOLCHAIN).read_text(encoding="utf-8"))["profiles"]
                if p["id"] == PROFILE]
    pins, flags = profile["toolchain"], profile["flags"]
    tools = [(args.cpp, pins["cpp_sha256"]), (args.cc1, pins["cc1_sha256"]),
             (args.assembler, pins["as_sha256"])]
    if args.windows_runner:
        tools.append((args.windows_runner, pins["windows_runner_sha256"]))
    prefix = []
    if args.wsl:
        # Keep the many small include file writes on the native filesystem.
        prefix = ["wsl.exe", "-d", args.wsl]
        if args.wsl_user:
            prefix += ["-u", args.wsl_user]
        prefix.append("--")
        paths = [p.as_posix() for p, _ in tools]
        if not all(p.startswith("/") for p in paths):
            raise ValueError("supply absolute Linux tool paths with --wsl")
        hashes = [line.split()[0] for line in subprocess.check_output(
            [*prefix, "sha256sum", "--", *paths], text=True).splitlines()]
    else:
        paths = [str(p.resolve()) for p, _ in tools]
        hashes = [hashlib.sha256(p.read_bytes()).hexdigest() for p, _ in tools]
    for path, actual, (_, pin) in zip(paths, hashes, tools, strict=True):
        if actual != pin:
            raise ValueError(f"{path} differs from its pin in {TOOLCHAIN}, profile {PROFILE}")
    cpp, cc1, assembler, *runner = paths
    return [[*prefix, cpp, *flags["cpp"]],
            [*prefix, *runner, cc1, *flags["cc1"], "blocks.i", "-o", "blocks.s"],
            [*prefix, assembler, *flags["as"], "-o", "blocks.o", "blocks.s"]]


def compiled(path):
    """The bytes of every global object of an ELF object, by name.  None may need a relocation."""
    data = path.read_bytes()
    if data[:6] != b"\x7fELF\x01\x01" or struct.unpack_from("<H", data, 18)[0] != 8:
        raise ValueError(f"{path}: not a little-endian MIPS object")
    shoff, = struct.unpack_from("<I", data, 32)
    count, = struct.unpack_from("<H", data, 48)
    sections = [elf.SECTION_HEADER.unpack_from(data, shoff + i * elf.SECTION_HEADER.size)
                for i in range(count)]
    relocated = {s[7] for s in sections if s[1] in (4, 9) and s[5]}
    table, = [s for s in sections if s[1] == elf.SHT_SYMTAB]
    strings = sections[table[6]][4]
    result = {}
    for at in range(table[4], table[4] + table[5], elf.ELF_SYMBOL.size):
        name_at, value, size, info, _, index = elf.ELF_SYMBOL.unpack_from(data, at)
        if info != 0x11:                        # a global object
            continue
        name = data[strings + name_at:data.index(b"\0", strings + name_at)].decode("ascii")
        if name in result or not 0 < index < count or index in relocated:
            raise ValueError(f"invalid or relocatable data symbol {name}")
        kind, offset, extent = (sections[index][i] for i in (1, 4, 5))
        if kind not in (elf.SHT_PROGBITS, elf.SHT_NOBITS) or value + size > extent:
            raise ValueError(f"invalid or relocatable data symbol {name}")
        result[name] = (bytes(size) if kind == elf.SHT_NOBITS
                        else data[offset + value:offset + value + size])
    return result


def literals(layout, raw, cache):
    """The include text of one block: the values of the disc as C initialisers."""
    key = layout, raw
    if key not in cache:
        values = [layout.literal(raw, i) for i in range(0, len(raw), layout.size)]
        cache[key] = "".join(", ".join(values[i:i + 12]) + ",\n" for i in range(0, len(values), 12))
    return cache[key]


def verify_program(key, places, blocks, definitions, types, preamble, commands, failed=None, cache=None):
    version, program = key
    cache = {} if cache is None else cache
    work = ROOT / "build/data" / version / program
    inc = work / "data_inc"
    inc.mkdir(parents=True, exist_ok=True)
    source = [preamble]
    includes = {}
    expected = {}
    for p, section, raw in read_program(version, program, places):
        label = places[p]
        b = blocks[label]
        layout = types[b.kind]
        if not layout.fits(p, raw):
            raise ValueError(f"{label}: {b.kind} cannot represent {p}")
        if found := re.search(r'"data_inc/(.+)"', definitions[label]):
            filename = found[1]
            includes[filename] = literals(layout, raw, cache)
            save(inc / filename, includes[filename])
        elif f"[SIZE_{b.name}]" in definitions[label]:
            source.append(f"#define SIZE_{b.name} {p.size // layout.size}")
        source.extend([definitions[label],
                       f"typedef char check_{b.name}[(sizeof({b.kind}) == {layout.size} && "
                       f"sizeof({b.name}) == {p.size}) ? 1 : -1];"])
        expected[b.name] = section, raw, label
    unit = "\n".join(source) + "\n"
    save(work / "blocks.c", unit)
    # The old 32-bit cpp cannot stat the large inode numbers of some mounted file systems.
    # Expand the one permitted include form here and give it the text on stdin.
    text = re.sub(r'#include "data_inc/([^"]+\.inc)"', lambda m: includes[m[1]], unit)
    with (work / "blocks.i").open("wb") as out:
        subprocess.run(commands[0], cwd=work, input=text.encode(), stdout=out, check=True)
    for cmd in commands[1:]:
        subprocess.run(cmd, cwd=work, check=True)
    actual = compiled(work / "blocks.o")
    if expected.keys() != actual.keys():
        raise ValueError(f"{program}: unexpected symbol set {sorted(expected.keys() ^ actual.keys())[:5]}")
    totals, matched = Counter(), Counter()
    for name, (section, raw, label) in expected.items():
        totals[section] += len(raw)
        if actual[name] == raw:
            matched[section] += len(raw)
        else:
            if failed is not None:
                failed.add(label)
            print(f"{version} {program}: mismatch in {name}", file=sys.stderr)
    print(version, program, sum(matched.values()), "/", sum(totals.values()), flush=True)
    return [(version, program, s, size, matched[s]) for s, size in totals.items()]


def progress():
    path = ROOT / PROGRESS
    result = {}
    if path.exists():
        for version, program, section, total, matched in rows(path):
            key = version, program, section
            if (key in result or version not in versions.BY_KEY or int(total) <= 0
                    or not 0 <= int(matched) <= int(total)):
                raise ValueError(f"invalid data progress for {key}")
            result[key] = int(total), int(matched)
    return result


def measures(total, matched):
    return {"total_data": str(total), "matched_data": str(matched),
            "matched_data_percent": 100.0 * matched / total if total else 0.0}


def by_program(version):
    """Program -> (bytes of its initialised data, bytes that match)."""
    result = defaultdict(lambda: (0, 0))
    for (v, program, _), (total, matched) in progress().items():
        if v == version:
            result[program] = result[program][0] + total, result[program][1] + matched
    return dict(result)


def check_progress(groups):
    sizes = Counter()
    boot = {}
    for version in {p.version for places in groups.values() for p in places}:
        path = ROOT / "config/versions" / version / "programs.tsv"
        boot[version] = [(s, int(a, 16), int(a, 16) + int(n))
                         for name, s, a, n, *_ in rows(path) if name == "boot" and s in BOOT_SECTIONS]
    for places in groups.values():
        for p in places:
            section = ".data"
            if folder(p.program) == "boot":
                section, = [s for s, a, b in boot[p.version] if a <= p.offset and p.offset + p.size <= b]
            sizes[p.version, p.program, section] += p.size
    recorded = {key: n for key, (n, _) in progress().items()}
    if sizes != recorded:
        raise ValueError("data progress does not cover the placement tables")


def verify(args, groups, types, preamble):
    blocks, definitions, _ = check(groups, types)
    commands = compiler(args)
    results = [(*k, *v) for k, v in progress().items() if args.version and k[0] != args.version]
    all_places = programs(groups)
    cache = {}
    keys = [key for key in all_places if not args.version or key[0] == args.version]
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for measured_rows in pool.map(lambda key: verify_program(
                key, all_places[key], blocks, definitions, types, preamble, commands, None, cache), keys):
            results.extend(measured_rows)
    header = "# version\tprogram\tsection\tbytes\tbytes that match\n"
    save(ROOT / PROGRESS, header + "".join("\t".join(map(str, r)) + "\n" for r in sorted(results)))
    if any(r[3] != r[4] for r in results if not args.version or r[0] == args.version):
        raise ValueError("data mismatch")


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", choices=("split", "rewrite", "verify", "check", "set"))
    parser.add_argument("labels", nargs="*")
    parser.add_argument("--version", choices=tuple(versions.BY_KEY))
    parser.add_argument("--name")
    parser.add_argument("--type")
    parser.add_argument("--comment")
    parser.add_argument("--cpp", type=Path)
    parser.add_argument("--cc1", type=Path)
    parser.add_argument("--as", dest="assembler", type=Path)
    parser.add_argument("--windows-runner", type=Path, metavar="PATH",
                        help="start the Windows compiler through this pinned loader (wibo)")
    parser.add_argument("--wsl", metavar="DISTRO", help="run the tools in WSL from Windows")
    parser.add_argument("--wsl-user")
    parser.add_argument("-j", "--jobs", type=int, default=1, help="programs to compile in parallel")
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    if args.command != "set" and (args.labels or args.type or args.name or args.comment):
        parser.error("labels and edits require set")
    # Refuse gaps and out-of-section input before publishing any coverage.
    import data_places
    for version in measured():
        for path, scope in data_places.tables(version):
            data_places.validate(path.read_text(encoding="utf-8").splitlines(), scope)
    groups = placements()
    types, preamble = layouts()
    if args.command == "split":
        split(groups, types)
    elif args.command == "verify":
        if not all((args.cpp, args.cc1, args.assembler)):
            parser.error("verify requires --cpp, --cc1 and --as")
        verify(args, groups, types, preamble)
    elif args.command == "check":
        check(groups, types)
        check_progress(groups)
    else:
        edit(args, groups, types)
    print(f"{len(groups)} data blocks")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError, KeyError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))
