#!/usr/bin/env python3
"""Original assembly is listed with its evidence; the report counts it apart from the C.

    python3 -m unittest discover -s tests
"""

from __future__ import annotations

import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import gen_progress_report as report  # noqa: E402
import handwritten_asm as asm  # noqa: E402


class HandwrittenAsmTest(unittest.TestCase):
    def setUp(self) -> None:
        self.rows = asm.read_rows()

    def test_the_table_agrees_with_the_unit_tables(self) -> None:
        counts = asm.check(self.rows)
        self.assertEqual(counts["boot_units"] + counts["level_units"], len(self.rows))
        self.assertEqual(sum(counts["classes"].values()), len(self.rows))

    def test_the_report_counts_it_as_finished_and_not_as_c(self) -> None:
        data = json.loads((ROOT / "progress/report.json").read_text(encoding="utf-8"))
        categories = {item["id"]: item["measures"] for item in data["categories"]}
        size = sum(int(row["bytes"]) for row in self.rows)
        self.assertEqual(int(categories["original_asm"]["total_code"]), size)
        self.assertEqual(int(categories["original_asm"]["matched_code"]), size)
        self.assertEqual(int(categories["c_source"]["matched_code"]) + size,
                         int(data["measures"]["matched_code"]))
        self.assertEqual(categories["c_source"]["total_code"], data["measures"]["total_code"])
        self.assertLessEqual(int(categories["pure_c"]["matched_code"]),
                             int(categories["c_source"]["matched_code"]))
        names = report.original_units()
        self.assertEqual(len(names), len(self.rows))
        self.assertLessEqual(names, {item["name"] for item in data["units"]})

    def test_wrong_rows_are_refused(self) -> None:
        row = next(item for item in self.rows if item["scope"] == "boot" and item["class"] != "tail")
        tail = next(item for item in self.rows if item["class"] == "tail")
        for rows, message in (
                (self.rows + [row], "listed twice"),
                ([{**row, "class": "sync"}], "unknown class"),
                ([{**row, "confidence": "sure"}], "unknown confidence"),
                ([{**row, "bytes": str(int(row["bytes"]) + 4)}], "differs from the unit table"),
                ([{**row, "name": "func_00000000"}], "not a unit"),
                ([tail], "behind another row")):
            with self.assertRaisesRegex(ValueError, message):
                asm.check(rows)

    def test_a_unit_with_a_source_is_refused(self) -> None:
        row = next(item for item in self.rows if item["scope"] == "boot")
        unit = {"name": row["name"], "address": row["start"], "size": row["bytes"], "matched": "1"}
        with self.assertRaisesRegex(ValueError, "already matches"):
            asm.check([row], boot=[unit], levels=[])

    def test_the_evidence_of_each_class(self) -> None:
        for kind, word, other in (
                ("cop0", 0x42000018, 0x03E00008),         # eret
                ("vu0", 0xD8A40000, 0xC4A40000),          # lqc2, not lwc1
                ("mmi", 0x70A21489, 0x70A014A9),          # pand, not the por move
                ("fpu", 0x4448F800, 0x44080000),          # cfc1, not mfc1
                ("syscall", 0x0000000C, 0x0000000D),      # syscall, not break
                ("system", 0xBD180000, 0x8D180000),       # cache, not lw
                ("at-register", 0x0020F809, 0x0040F809),  # jalr $at, not jalr $v0
                ("tail", 0x03E00008, 0x00000000)):
            self.assertTrue(asm.evidence_holds(kind, (word,)), kind)
            self.assertFalse(asm.evidence_holds(kind, (other,)), kind)
        # A system call with a return behind it is a library function, which C can write.
        self.assertFalse(asm.evidence_holds("syscall", (0x0000000C, 0x03E00008, 0)))


if __name__ == "__main__":
    unittest.main()
