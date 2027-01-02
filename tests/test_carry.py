#!/usr/bin/env python3
"""Tests of the search for the USA functions in another release.  All data is synthetic."""

from __future__ import annotations

import struct
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import carry  # noqa: E402
import link_module  # noqa: E402

JR_RA, NOP = 0x03E00008, 0


def words(*values: int) -> bytes:
    return struct.pack(f"<{len(values)}I", *values)


def body(number: int, size: int = 24) -> bytes:
    """A function of its own: loads of one number, a return."""
    return words(*[0x24020000 | number] * (size // 4 - 2), JR_RA, NOP)


class Program:
    """What `carry` reads of a module: its masked code and its symbols."""

    def __init__(self, text: bytes, exports: dict[str, int], start: int = 0x80) -> None:
        self.text, self.exports, self.code = text, exports, (start, start + len(text))

    def pattern(self, start: int, end: int) -> bytes:
        return self.text[start - self.code[0]:end - self.code[0]]


def table(path: Path, fields: list[str], rows: list[list[object]]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join("\t".join(map(str, row)) for row in [fields, *rows]) + "\n",
                    encoding="utf-8")


class ModuleTest(unittest.TestCase):
    def setUp(self) -> None:
        # The other release has eight more bytes in the third function.
        self.bodies = [(0x80, 24, "a.c"), (0x98, 24, "b.c"), (0xB0, 24, "c.c"), (0xC8, 24, "d.c"),
                       (0xE0, 24, "e.c")]
        usa = b"".join(body(number) for number in (1, 2, 3, 4, 5))
        other = body(1) + body(2) + body(9, 32) + body(4) + body(5)
        self.pair = carry.Pair(Program(usa, {"a": 0x80, "c": 0xB0, "e": 0xE0}),
                               Program(other, {"a": 0x80, "c": 0xB0, "e": 0xE8}))

    def test_names_and_neighbours(self) -> None:
        self.assertEqual(carry.carry(self.pair, self.bodies),
                         {0x80: 0x80, 0x98: 0x98, 0xC8: 0xD0, 0xE0: 0xE8})

    def test_a_body_that_a_table_answers_for_is_left_out(self) -> None:
        self.assertNotIn(0x98, carry.carry(self.pair, self.bodies, {0x98}))

    def test_the_only_copy_in_a_gap(self) -> None:
        usa = Program(body(1) + body(2) + body(3), {"a": 0x80})
        other = Program(body(1) + body(7, 32) + body(2) + body(8, 40) + body(3, 24), {"a": 0x80})
        bodies = [(0x80, 24, "a.c"), (0x98, 24, "b.c"), (0xB0, 24, "c.c")]
        self.assertEqual(carry.carry(carry.Pair(usa, other), bodies),
                         {0x80: 0x80, 0x98: 0xB8, 0xB0: 0xF8})


class BootTest(unittest.TestCase):
    def test_the_distance_changes_as_seldom_as_possible(self) -> None:
        call = 0x0C000000
        usa = b"".join([words(call | 0x100, NOP, JR_RA, NOP), body(2, 32), body(3, 16), body(3, 16),
                        words(call | 0x200, NOP, JR_RA, NOP)])
        other = b"".join([words(call | 0x0FE, NOP, JR_RA, NOP), body(6, 24), body(3, 16), body(3, 16),
                          words(call | 0x1FE, NOP, JR_RA, NOP)])
        bodies = [(0x1000, 16, "a.c"), (0x1010, 32, "b.c"), (0x1030, 16, "c.c"), (0x1040, 16, "d.c"),
                  (0x1050, 16, "e.c")]
        self.assertEqual(carry.carry_boot(usa, other, 0x1000, bodies),
                         {0x1000: 0x1000, 0x1030: 0x1028, 0x1040: 0x1038, 0x1050: 0x1048})

    def test_same_word(self) -> None:
        self.assertTrue(carry.same_word(0x0C000100, 0x0C000200))        # jal
        self.assertTrue(carry.same_word(0x3C040010, 0x3C040020))        # lui
        self.assertFalse(carry.same_word(0x3C040010, 0x3C050010))       # another register
        self.assertFalse(carry.same_word(0x28420010, 0x28420020))       # slti: a plain number


class TableTest(unittest.TestCase):
    BODIES = [(0x80, 8, "a.c"), (0x88, 8, "b.c"), (0x90, 8, "c.c"), (0x98, 8, "d.c")]

    def test_runs_and_back(self) -> None:
        runs = carry.runs_of(self.BODIES, {0x80: 0x80, 0x88: 0x88, 0x98: 0xA0})
        self.assertEqual(runs, [(0x80, 0x88, 2, 0), (0x98, 0x98, 1, 8)])
        rows = [dict(zip(carry.RUN_FIELDS, ("M", hex(first), hex(last), str(count), str(shift))))
                for first, last, count, shift in runs]
        self.assertEqual(carry.expand(self.BODIES, rows), [
            (0x80, 8, "a.c", 0x80), (0x88, 8, "b.c", 0x88), (0xA0, 8, "d.c", 0x98)])
        with self.assertRaises(ValueError):
            carry.expand(self.BODIES[:1], rows)

    def test_the_bodies_of_a_release(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            usa, version = root / "bodies.tsv", SimpleNamespace(config=root / "pal")
            table(usa, ["module", "offset", "size", "source"],
                  [["FE.REL", hex(at), size, source] for at, size, source in self.BODIES])
            table(version.config / "levels/runs.tsv", carry.RUN_FIELDS, [["FE.REL", "0x80", "0x88", 2, 0]])
            own = version.config / "levels/placements.tsv"
            table(own, carry.PLACEMENT_FIELDS, [["FE.REL", "0x90", 16, "src/pal/c.c", "0x90"],
                                                ["FE.REL", "0xA0", 8, "src/pal/new.c", ""]])
            before, carry.LEVEL_BODIES = carry.LEVEL_BODIES, usa
            try:
                self.assertEqual(carry.bodies(version)["FE.REL"], [
                    (0x80, 8, "a.c", 0x80), (0x88, 8, "b.c", 0x88), (0x90, 16, "src/pal/c.c", 0x90),
                    (0xA0, 8, "src/pal/new.c", None)])
                table(own, carry.PLACEMENT_FIELDS, [["FE.REL", "0x8C", 16, "src/pal/c.c", "0x90"]])
                with self.assertRaisesRegex(ValueError, "overlap"):
                    carry.bodies(version)
                table(own, carry.PLACEMENT_FIELDS, [["FE.REL", "0x90", 8, "src/pal/b.c", "0x88"]])
                with self.assertRaisesRegex(ValueError, "two places"):
                    carry.bodies(version)
            finally:
                carry.LEVEL_BODIES = before


class NameTest(unittest.TestCase):
    def test_a_release_names_a_constructor_otherwise(self) -> None:
        source = link_module.SourceObject(b"", (), b"", (), (("ctor.aaaa", 0), ("f", 8)), (), 0, 8)
        self.assertEqual(link_module.renamed(source, {"ctor.aaaa": "ctor.bbbb"}).defines,
                         (("ctor.bbbb", 0), ("f", 8)))
        self.assertIs(link_module.renamed(source, {"other": "x"}), source)


if __name__ == "__main__":
    unittest.main()
