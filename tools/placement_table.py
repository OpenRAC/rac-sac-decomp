#!/usr/bin/env python3
"""Read the placement tables of the campaign.

A placement says *where* a proved body lives; a source says *what* it is.
The two facts are kept in two tables, because a source carried by hundreds of
placements must not repeat its hashes hundreds of times:

- ``bodies.tsv`` -- one row per placement: module, offset, size, source;
- ``body_sources.tsv`` -- one row per source: source, source_sha256_lf,
  object_sha256, profile, proof, body_sha256.

The two tables are joined by the source name, which is the name of the file
under ``src/``.
"""

from __future__ import annotations

import csv
from pathlib import Path

PLACEMENT_FIELDS = ["module", "offset", "size", "source"]
SOURCE_FIELDS = ["source", "source_sha256_lf", "object_sha256", "profile",
                 "proof", "body_sha256"]


def records(path: Path) -> list[dict[str, str]]:
    """Read a TSV, skipping the comment lines."""
    if not path.is_file():
        return []
    with path.open(encoding="utf-8", newline="") as handle:
        return list(csv.DictReader((line for line in handle
                                    if not line.startswith("#")), delimiter="\t"))


def sources(path: Path) -> dict[str, dict[str, str]]:
    """Read the source table, by source name."""
    return {row["source"]: row for row in records(path) if row.get("source")}


def cell_flags(cell: str, default: str) -> str:
    """The cc1 flags of a source: the part of its profile cell after the colon.

    A profile cell is ``<profile id>:<flags>`` (``gnu-ee-20261015:-O2 -G0
    -fno-gcse``): flags are chosen per source, as in the sibling projects.  A
    cell without flags takes the profile's own.
    """
    _profile, separator, flags = cell.partition(":")
    flags = flags.strip()
    if not separator or not flags:
        return default
    return flags if flags.split()[0] == "-quiet" else f"-quiet {flags}"


def is_cxx(name: str) -> bool:
    """Whether a source is C++: `<unit>.cc` beside the `<unit>.c` ones."""
    return name.endswith(".cc")


def compiler_key(name: str) -> str:
    """The entry of a profile that compiles a source: cc1, or cc1plus for C++."""
    return "cc1plus" if is_cxx(name) else "cc1"


def harness_options(source: str, cell: str, profiles: dict[str, dict]) -> list[str]:
    """Harness options for a source whose profile cell is `cell` (empty when unknown).

    The profile must name the compiler of the source's language; only a .c
    source may fall back on the default tools of the harness.
    """
    profile = profiles.get(cell.split(":")[0])
    if not profile and not is_cxx(source):
        return []
    compiler = (profile or {}).get(compiler_key(source))
    if not compiler:
        raise ValueError(f"{source}: its profile names no {compiler_key(source)}")
    options = ["--cpp", profile["cpp"], "--cc1", compiler,
               "--flags", cell_flags(cell, profile["flags"]), "--work", profile["work"]]
    if profile.get("as"):
        options += ["--as", profile["as"]]
    return options


def join(placement_table: Path, source_table: Path) -> list[dict[str, str]]:
    """Return the full rows: the placement, with the facts of its source."""
    known = sources(source_table)
    rows: list[dict[str, str]] = []
    for row in records(placement_table):
        source = known.get(row.get("source", ""), {})
        merged = dict(row)
        for field in SOURCE_FIELDS:
            if field != "source":
                merged[field] = source.get(field, "")
        rows.append(merged)
    return rows
