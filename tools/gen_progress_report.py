#!/usr/bin/env python3
"""
Progress report for ByteMatch (bytematch.dev), in objdiff's report format (version 2).

ByteMatch reads each `report.json` from the `progress` branch, which Crow CI's publish
workflow writes (.crow/; `reports.json` there names each version's report). Its map draws
one tile per unit, grouped in folders by the unit names, sized by code bytes and
coloured by how much of the unit is matched.

The units are the candidate functions of `tools/function_units.py`, one each:
  - boot/<func_ADDRESS>: the candidate functions of the boot .text;
  - levels/<directory>/<name>: the level functions, each counted once however
    many modules carry it, in the directory where src/levels keeps its source
    (shared/ for a function found in several modules).
Zero alignment padding is not code. A unit is matched when one C source is
linked at every placement of its function; a source linked at some of them
gives a partial (fuzzy) match. The headline measures are the sums of the units,
so the map, the categories and the totals agree. These are candidate functions,
not a reviewed function catalogue.

The retail code that config/handwritten_asm.tsv lists as original assembly has no
C source and needs none. The headline counts it as finished work, as the reports
of rac1-decomp, rac2-decomp and rac3-decomp do (the maintainer's decision of
2026-12-26). Three categories of the whole program say what is what:
  - "c_source" counts only the functions with a C source;
  - "pure_c" counts only those whose source is C alone. The others use an
    instruction helper or a system block (tools/c_source_policy.py holds the
    closed lists);
  - "original_asm" holds the units of original assembly alone.

The initialised data of progress/data.tsv (tools/data_in_c.py, docs/contributing/data-in-c.md)
has its own measures, total_data and matched_data, in the release total, in "boot", in "levels"
and in the category of each module.  It has no unit: data has no function to show.  Each program
counts all of its data, because its data is compared whole; code is counted once per function.
The code figures do not depend on it.

The PAL release has no gate yet: its report keeps the US denominator per
directory and no matched C.

Usage:
  python3 tools/gen_progress_report.py            # write progress/report.json and progress/pal/report.json
  python3 tools/gen_progress_report.py --check    # CI: fail if the committed reports are out of date

The report holds names, addresses, sizes and percentages -- no retail bytes.
"""

from __future__ import annotations

import argparse
import csv
import json
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import data_in_c  # noqa: E402
import versions  # noqa: E402
from c_source_policy import instruction_helpers  # noqa: E402
from handwritten_asm import read_rows as original_assembly  # noqa: E402
from level_names import LEVEL_NAMES, MODULE_DIRS, SHARED  # noqa: E402

LEVEL_UNITS = ROOT / "config/levels/units.tsv"
BOOT_UNITS = ROOT / "config/boot/units.tsv"
REPORTS = {"us": ROOT / "progress/report.json", "pal": ROOT / "progress/pal/report.json"}


def read_tsv(path: Path) -> list[dict[str, str]]:
    if not path.is_file():
        return []
    with path.open(encoding="utf-8", newline="") as f:
        return list(csv.DictReader((line for line in f if not line.startswith("#")), delimiter="\t"))


def make_measures(total: int, matched: int, fuzzy_bytes: float, functions: int,
                  matched_functions: int, units: int) -> dict[str, object]:
    """uint64 fields are strings, as in protobuf JSON."""
    if not (0 <= matched <= total and 0 <= matched_functions <= functions):
        raise ValueError("matched code or functions exceed their totals")
    return {
        "fuzzy_match_percent": 100.0 * fuzzy_bytes / total if total else 0.0,
        "total_code": str(total),
        "matched_code": str(matched),
        "matched_code_percent": 100.0 * matched / total if total else 0.0,
        "total_functions": functions,
        "matched_functions": matched_functions,
        "matched_functions_percent": 100.0 * matched_functions / functions if functions else 0.0,
        "complete_code": "0",
        "complete_code_percent": 0.0,
        "total_units": units,
        "complete_units": 0,
    }


def unit(name: str, size: int, fraction: float, is_function: bool, category: str,
         source: str = "", function: str = "") -> dict[str, object]:
    """One map tile; fields that are zero are left out, as protobuf JSON allows."""
    matched = fraction >= 1.0
    measures: dict[str, object] = {"total_code": str(size)}
    if fraction:
        measures["fuzzy_match_percent"] = 100.0 * fraction
    if matched:
        measures["matched_code"] = str(size)
        measures["matched_code_percent"] = 100.0
    if is_function:
        measures["total_functions"] = 1
        if matched:
            measures["matched_functions"] = 1
            measures["matched_functions_percent"] = 100.0
    item: dict[str, object] = {"name": name, "measures": measures}
    if matched and function:
        item["functions"] = [{"name": function, "size": str(size), "fuzzy_match_percent": 100.0}]
    metadata: dict[str, object] = {"progress_categories": [category]}
    if source:
        metadata["source_path"] = source
    item["metadata"] = metadata
    return item


def boot_units() -> list[dict[str, object]]:
    rows = read_tsv(BOOT_UNITS)
    # Map tiles need unique names: a library routine linked several times (the
    # copies of one inline destructor) adds its address.
    counts = Counter(row["name"] for row in rows)
    units = []
    for row in rows:
        matched = row["matched"] == "1"
        leaf = row["name"] if counts[row["name"]] == 1 else f"{row['name']}.{row['address']}"
        units.append(unit(f"boot/{leaf}", int(row["size"]), 1.0 if matched else 0.0,
                          row["kind"] == "function", "boot", row["source"], row["name"]))
    return units


def level_units() -> list[dict[str, object]]:
    units = []
    for row in read_tsv(LEVEL_UNITS):
        placements, matched = int(row["placements"]), int(row["matched_placements"])
        source = row["source"] if matched else ""
        units.append(unit(f"levels/{row['home']}/{row['file']}", int(row["size"]),
                          matched / placements, row["kind"] == "function", row["home"],
                          source, row["name"]))
    return units


def totals(units: list[dict[str, object]]) -> dict[str, object]:
    total = matched = functions = matched_functions = 0
    fuzzy = 0.0
    for item in units:
        m = item["measures"]
        size = int(m["total_code"])
        total += size
        matched += int(m.get("matched_code", 0))
        fuzzy += size * float(m.get("fuzzy_match_percent", 0.0)) / 100.0
        functions += int(m.get("total_functions", 0))
        matched_functions += int(m.get("matched_functions", 0))
    return make_measures(total, matched, fuzzy, functions, matched_functions, len(units))


def data_measures(programs: dict[str, tuple[int, int]], wanted) -> dict[str, object]:
    """The data of the wanted programs, or nothing when none of it was compared."""
    rows = [programs[name] for name in wanted if name in programs]
    if not rows:
        return {}
    return data_in_c.measures(sum(total for total, _ in rows), sum(matched for _, matched in rows))


def category(category_id: str, name: str, units: list[dict[str, object]],
             data: dict[str, object] | None = None) -> dict[str, object]:
    return {"id": category_id, "name": name, "measures": {**totals(units), **(data or {})}}


def pure_c(units: list[dict[str, object]]) -> list[dict[str, object]]:
    """The same units, where a source with an instruction helper earns no match."""
    out = []
    for item in units:
        source = item["metadata"].get("source_path", "")
        if source and instruction_helpers((ROOT / source).read_text(encoding="utf-8")):
            m = item["measures"]
            item = {**item, "measures": {key: m[key] for key in ("total_code", "total_functions")
                                         if key in m}}
        out.append(item)
    return out


def original_units() -> set[str]:
    """Unit names of the retail code that was written as assembly."""
    homes = {row["file"]: row["home"] for row in read_tsv(LEVEL_UNITS)}
    return {f"boot/{row['name']}" if row["scope"] == "boot"
            else f"levels/{homes[row['name']]}/{row['name']}" for row in original_assembly()}


def finished(units: list[dict[str, object]], names: set[str]) -> list[dict[str, object]]:
    """The same units, where original assembly counts as done."""
    out = []
    for item in units:
        if item["name"] in names:
            m = item["measures"]
            done = {**m, "fuzzy_match_percent": 100.0, "matched_code": m["total_code"],
                    "matched_code_percent": 100.0}
            if "total_functions" in m:
                done.update(matched_functions=m["total_functions"], matched_functions_percent=100.0)
            item = {**item, "measures": done}
        out.append(item)
    return out


def directory_titles() -> dict[str, tuple[str, str]]:
    """Directory -> (category id, title) of each module."""
    out = {}
    for module, directory in MODULE_DIRS.items():
        slug, title = LEVEL_NAMES[module.removesuffix(".REL")]
        out[directory] = (slug, title if module in title else f"{title} ({module})")
    return out


def generate_report(v: versions.Version) -> dict[str, object]:
    boot = boot_units()
    levels = level_units()
    titles = directory_titles()
    data = data_in_c.by_program(v.key)
    if v.key != "us":
        # The bodies are proved on the USA programs only: the other release keeps the
        # same denominator per directory and no matched C until it has its own gate.
        sizes: dict[str, tuple[int, int]] = defaultdict(lambda: (0, 0))
        for item in levels:
            home = item["metadata"]["progress_categories"][0]
            code, functions = sizes[home]
            sizes[home] = (code + int(item["measures"]["total_code"]),
                           functions + int(item["measures"].get("total_functions", 0)))
        boot_total = sum(int(item["measures"]["total_code"]) for item in boot)
        boot_functions = sum(int(item["measures"].get("total_functions", 0)) for item in boot)
        boot = [{"name": "boot/executable",
                 "measures": {"total_code": str(boot_total), "total_functions": boot_functions},
                 "metadata": {"progress_categories": ["boot"]}}]
        levels = [{"name": f"levels/{home}",
                   "measures": {"total_code": str(code), "total_functions": functions},
                   "metadata": {"progress_categories": [home]}}
                  for home, (code, functions) in sorted(sizes.items())]
    sources = [category("c_source", "Whole program, functions with a C source", boot + levels),
               category("pure_c", "Whole program, sources without an instruction helper",
                        pure_c(boot + levels))]
    if v.key == "us":
        names = original_units()
        boot, levels = finished(boot, names), finished(levels, names)
        sources.append(category("original_asm", "Original assembly: finished, without a C source",
                                [item for item in boot + levels if item["name"] in names]))
    categories = [category("boot", f"Boot executable ({v.exe})", boot, data_measures(data, [v.exe])),
                  category("levels", "Level modules (each function counted once)", levels,
                           data_measures(data, MODULE_DIRS)),
                  *sources]
    by_home: dict[str, list[dict[str, object]]] = defaultdict(list)
    for item in levels:
        by_home[item["metadata"]["progress_categories"][0]].append(item)
    modules = {directory: module for module, directory in MODULE_DIRS.items()}
    for directory, (slug, title) in titles.items():
        categories.append(category(slug, f"{title}: functions of this module only",
                                   by_home.get(directory, []),
                                   data_measures(data, [modules[directory]])))
    categories.append(category(SHARED, "Level functions shared by several modules",
                               by_home.get(SHARED, [])))
    return {
        "version": 2,
        "measures": {**totals(boot + levels), **data_measures(data, data)},
        "units": boot + levels,
        "categories": categories,
    }


def dumps(report: dict[str, object]) -> str:
    """JSON with one unit and one category per line, so diffs stay readable."""
    def line(item: object) -> str:
        return json.dumps(item, separators=(",", ":"))
    return "\n".join([
        "{",
        f' "version": {report["version"]},',
        f' "measures": {line(report["measures"])},',
        ' "units": [',
        ",\n".join("  " + line(item) for item in report["units"]),
        " ],",
        ' "categories": [',
        ",\n".join("  " + line(item) for item in report["categories"]),
        " ]",
        "}",
    ]) + "\n"


def write_reports() -> None:
    for key, path in REPORTS.items():
        v = versions.get(key)
        report = generate_report(v)
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(dumps(report), encoding="utf-8", newline="\n")
        m = report["measures"]
        print(f"wrote {path.relative_to(ROOT).as_posix()} ({v.id}): "
              f"{m['matched_code_percent']:.2f}% code ({m['matched_code']}/{m['total_code']} "
              f"bytes), {m['matched_functions']}/{m['total_functions']} functions, "
              f"{m['total_units']} units"
              + (f", {m['matched_data']}/{m['total_data']} bytes of data" if "total_data" in m else ""))
    (ROOT / "progress/functional.json").write_text("[]\n", encoding="utf-8", newline="\n")


def check_reports() -> bool:
    for key, path in REPORTS.items():
        if not path.is_file():
            print("progress reports are missing; run 'python3 tools/gen_progress_report.py'",
                  file=sys.stderr)
            return False
        if dumps(generate_report(versions.get(key))) != path.read_text(encoding="utf-8"):
            print(f"{path.relative_to(ROOT).as_posix()} is out of date; "
                  "re-run 'python3 tools/gen_progress_report.py'", file=sys.stderr)
            return False
    print("progress reports are current with the unit tables")
    return True


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true",
                        help="verify that committed reports are current")
    args = parser.parse_args()
    if args.check:
        sys.exit(0 if check_reports() else 1)
    write_reports()


if __name__ == "__main__":
    main()
