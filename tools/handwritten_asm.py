#!/usr/bin/env python3
"""Check and count the retail code listed as original assembly.

config/handwritten_asm.tsv lists units whose retail body was written as
assembly; its header gives the rule, the classes and the two degrees of
confidence. They are finished work, but not C: tools/gen_progress_report.py
counts them in its headline and leaves them out of the category c_source.

Usage:
  python3 tools/handwritten_asm.py     # check the table against the unit tables
  python3 tools/handwritten_asm.py --boot <executable> --modules <private dir>
                                       # also look for each row's evidence in the retail code

The default check needs no game data: every row is a unit of
config/boot/units.tsv or config/levels/units.tsv with the same start and size
and without a source. The second form reads private copies of the executable
and of the level modules, which are never in the repository, and checks that
the retail code of each row holds the instructions of its class (a row of the
class identity has none to look for). It does not prove that the original was
assembly: the evidence column says why.
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import json
import struct
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TABLE = ROOT / "config/handwritten_asm.tsv"
BOOT_UNITS = ROOT / "config/boot/units.tsv"
LEVEL_UNITS = ROOT / "config/levels/units.tsv"
MODULES = ROOT / "config/levels/modules.tsv"
TARGET = ROOT / "config/target.json"
HEADER = ["scope", "name", "start", "bytes", "class", "confidence", "evidence"]
CLASSES = ("cop0", "vu0", "mmi", "fpu", "syscall", "system", "at-register", "tail", "identity")
CONFIDENCE = ("proven", "likely")

# 128-bit groups (major opcode 0x1C, function field), and the operations that
# the compilers use as plain 128-bit moves: no evidence on their own.
MMI_GROUPS = (0x08, 0x09, 0x28, 0x29)
MMI_MOVES = {(0x29, 0x12), (0x09, 0x0E), (0x29, 0x0E)}  # por, pcpyld, pcpyud


def read_tsv(path: Path) -> list[dict[str, str]]:
    with path.open(encoding="utf-8", newline="") as handle:
        return list(csv.DictReader((line for line in handle if not line.startswith("#")), delimiter="\t"))


def read_rows(path: Path = TABLE) -> list[dict[str, str]]:
    rows = read_tsv(path)
    if not rows or list(rows[0]) != HEADER:
        raise ValueError(f"{path.name}: the header must be {' / '.join(HEADER)}")
    for row in rows:
        if None in row or any(not (value or "").strip() for value in row.values()):
            raise ValueError(f"{path.name}: incomplete row {row.get('name')}")
    return rows


def check(rows: list[dict[str, str]], boot: list[dict[str, str]] | None = None,
          levels: list[dict[str, str]] | None = None) -> dict[str, object]:
    """Compare the rows with the unit tables and return the counts."""
    boot_units = {row["name"]: row for row in (read_tsv(BOOT_UNITS) if boot is None else boot)}
    level_units = {row["file"]: row for row in (read_tsv(LEVEL_UNITS) if levels is None else levels)}
    ends = {(row["scope"], int(row["start"], 16) + int(row["bytes"])) for row in rows}
    seen: set[tuple[str, str]] = set()
    counts: Counter[str] = Counter()
    size = Counter()
    for row in rows:
        name, scope = row["name"], row["scope"]
        if row["class"] not in CLASSES:
            raise ValueError(f"{name}: unknown class {row['class']}")
        if row["confidence"] not in CONFIDENCE:
            raise ValueError(f"{name}: unknown confidence {row['confidence']}")
        if (scope, name) in seen:
            raise ValueError(f"{name}: listed twice")
        seen.add((scope, name))
        unit = (boot_units if scope == "boot" else level_units).get(name)
        if unit is None:
            raise ValueError(f"{name}: not a unit of {scope}")
        start = unit["address"] if scope == "boot" else unit["canonical"].split(":")[1]
        if (scope != "boot" and unit["canonical"].split(":")[0] != scope) \
                or int(start, 16) != int(row["start"], 16) or unit["size"] != row["bytes"]:
            raise ValueError(f"{name}: the start or the size differs from the unit table")
        if (unit["matched"] if scope == "boot" else unit["matched_placements"]) != "0":
            raise ValueError(f"{name}: a source already matches this unit")
        if row["class"] == "tail" and (scope, int(row["start"], 16)) not in ends:
            raise ValueError(f"{name}: a tail must stand behind another row")
        counts[row["class"]] += 1
        size["boot" if scope == "boot" else "levels"] += int(row["bytes"])
    number = Counter("boot" if row["scope"] == "boot" else "levels" for row in rows)
    return {"boot_units": number["boot"], "boot_bytes": size["boot"],
            "level_units": number["levels"], "level_bytes": size["levels"],
            "classes": {name: counts[name] for name in CLASSES if counts[name]}}


def evidence_holds(kind: str, words: tuple[int, ...]) -> bool:
    """Whether the instruction words hold what the class claims."""
    if kind == "cop0":
        return any(word >> 26 == 0x10 for word in words)
    if kind == "vu0":
        return any(word >> 26 in (0x12, 0x36, 0x3E) for word in words)
    if kind == "mmi":
        return any(word >> 26 == 0x1C and word & 0x3F in MMI_GROUPS
                   and (word & 0x3F, word >> 6 & 0x1F) not in MMI_MOVES for word in words)
    if kind == "fpu":  # cfc1 or ctc1
        return any(word >> 21 in (0x222, 0x226) for word in words)
    if kind == "syscall":
        return 0x0000000C in words and 0x03E00008 not in words
    if kind == "system":  # cache
        return any(word >> 26 == 0x2F for word in words)
    if kind == "at-register":  # jalr $at
        return any(word & 0xFFE0003F == 0x00200009 for word in words)
    if kind == "identity":  # ordinary instructions: the evidence is outside the retail code
        return True
    return kind == "tail" and words == (0x03E00008,)


def verify_retail(rows: list[dict[str, str]], boot: Path, modules: Path) -> int:
    data = boot.read_bytes()
    if hashlib.sha256(data).hexdigest() != json.loads(TARGET.read_text(encoding="utf-8"))["boot_sha256"]:
        raise ValueError("the executable differs from config/target.json")
    offset, = struct.unpack_from("<I", data, 28)
    entries, = struct.unpack_from("<H", data, 44)
    segments = [struct.unpack_from("<8I", data, offset + 32 * index) for index in range(entries)]
    hashes = {Path(row["path"]).name: row["sha256"] for row in read_tsv(MODULES)}
    images: dict[str, bytes] = {}
    for row in rows:
        start, size = int(row["start"], 16), int(row["bytes"])
        if row["scope"] == "boot":
            place = next(start - s[2] + s[1] for s in segments if s[0] == 1 and s[2] <= start < s[2] + s[4])
            image = data
        else:
            if row["scope"] not in images:
                images[row["scope"]] = (modules / row["scope"]).read_bytes()
                if hashlib.sha256(images[row["scope"]]).hexdigest() != hashes[row["scope"]]:
                    raise ValueError(f"{row['scope']} differs from config/levels/modules.tsv")
            image = images[row["scope"]]
            place = start
        if not evidence_holds(row["class"], struct.unpack_from(f"<{size // 4}I", image, place)):
            raise ValueError(f"{row['name']}: the retail code holds no {row['class']} evidence")
    return len(rows)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--boot", type=Path, help="private copy of the boot executable")
    parser.add_argument("--modules", type=Path, help="private directory of the extracted modules")
    args = parser.parse_args()
    if (args.boot is None) != (args.modules is None):
        parser.error("--boot and --modules go together")
    rows = read_rows()
    counts = check(rows)
    if args.boot is not None:
        print(f"the retail code holds the evidence of {verify_retail(rows, args.boot, args.modules)} rows")
    print(f"original assembly: {counts['boot_units']} boot units ({counts['boot_bytes']:,} bytes), "
          f"{counts['level_units']} level units ({counts['level_bytes']:,} bytes); "
          + ", ".join(f"{name} {number}" for name, number in counts["classes"].items())
          + "; not counted as C")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
