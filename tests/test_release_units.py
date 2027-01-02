#!/usr/bin/env python3
"""Tests of the unit tables of the other releases.  The repository test needs no disc."""

from __future__ import annotations

import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import function_units as fu  # noqa: E402
import gen_progress_report as report  # noqa: E402
import release_units as ru  # noqa: E402
import versions  # noqa: E402


class UnitTest(unittest.TestCase):
    def test_names(self) -> None:
        name = next(row for row in fu.records(fu.LEVEL_UNITS) if row["file"] != row["name"])
        self.assertEqual(ru.unit_name(name["file"]), name["name"])
        self.assertEqual(ru.unit_name("SCRN_ShowNothing__Fv_L01"), "SCRN_ShowNothing__Fv")
        self.assertEqual(ru.unit_name("func_PAL_L20_0F10D0"), "func_PAL_L20_0F10D0")

    def test_one_unit_for_all_places_of_a_source(self) -> None:
        source = "src/pal/levels/shared/Show__5Thingv.c"
        found = {"LEVEL2.REL": [(0x100, 8, source, 0x100), (0x200, 16, "src/levels/02_timing/b.c", None)],
                 "FE.REL": [(0x300, 8, source, 0x300)]}
        units = {unit["source"]: unit for unit in ru.sourced_units(found)}
        self.assertEqual(len(units), 2)
        self.assertEqual((units[source]["canonical"], units[source]["home"], units[source]["placements"]),
                         ("FE.REL:0x000300", "shared", 2))
        self.assertEqual(units["src/levels/02_timing/b.c"]["home"], "02_timing")
        found["FE.REL"] = [(0x300, 12, source, 0x300)]
        with self.assertRaisesRegex(ValueError, "several sizes"):
            ru.sourced_units(found)


class RepositoryTest(unittest.TestCase):
    def test_tables_and_sources_agree(self) -> None:
        for version in versions.OTHERS:
            self.assertEqual(ru.problems(version), [])

    def test_report_tiles_are_unique(self) -> None:
        for version in versions.OTHERS:
            levels, boot = report.unit_tables(version)
            names = [item["name"] for item in report.boot_units(boot) + report.level_units(levels)]
            self.assertEqual(len(names), len(set(names)))


if __name__ == "__main__":
    unittest.main()
