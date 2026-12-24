#!/usr/bin/env python3
"""Tests of the function bounds of the boot executable, on synthetic code."""

from __future__ import annotations

import csv
import json
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import boot_bounds as bounds  # noqa: E402
import boot_inventory as inventory  # noqa: E402
import function_units as units  # noqa: E402

BASE = 0x100000
TABLE = 0x200000
NOP = 0
JR_RA = 0x03E00008
JR_A0 = 0x00800008
SYSCALL = 0x0000000C
ERET = 0x42000018
MOVE = 0x0080102D              # move $v0, $a0
OPEN = 0x27BDFFF0              # addiu $sp, $sp, -16
CLOSE = 0x27BD0010             # addiu $sp, $sp, 16
SAVE_RA = 0xFFBF0000
LOAD_RA = 0xDFBF0000


def words(*values: int) -> bytes:
    return b"".join(struct.pack("<I", value) for value in values)


def branch(offset: int, opcode: int = 0x1040) -> int:
    """beqz $v0 (or 0x1000: b) over `offset` instructions from its delay slot."""
    return opcode << 16 | offset & 0xFFFF


def call(address: int, opcode: int = 3) -> int:
    return opcode << 26 | address >> 2


def switch_head(count: int) -> list[int]:
    """The dispatch of a compiled `switch` on $v1 with its table at TABLE."""
    return [0x2C620000 | count,          # sltiu $v0, $v1, count
            0x3C020000 | TABLE >> 16,    # lui $v0, %hi(table)
            0x00031880,                  # sll $v1, $v1, 2
            0x24420000 | TABLE & 0xFFFF,  # addiu $v0, $v0, %lo(table)
            0x00621821,                  # addu $v1, $v1, $v0
            0x8C640000,                  # lw $a0, 0($v1)
            JR_A0, NOP]


def find(code: list[int], certain: set[int] = frozenset(), possible: set[int] = frozenset(),
         table: list[int] = (), **options) -> bounds.Bounds:
    """The bounds of `code`; the starts are given as word indexes."""
    data = words(*[BASE + 4 * index for index in table])

    def read(address: int, size: int) -> bytes | None:
        at = address - TABLE
        return data[at:at + size] if 0 <= at and at + size <= len(data) else None

    return bounds.find_bounds(BASE, words(*code), {BASE + 4 * index for index in certain},
                              {BASE + 4 * index for index in possible}, read, **options)


def indexes(addresses) -> set[int]:
    return {(address - BASE) // 4 for address in addresses}


class JoinTest(unittest.TestCase):
    def test_switch_labels_are_joined(self) -> None:
        # The labels follow unconditional transfers: only the table connects them.
        code = switch_head(3) + [JR_RA, NOP, JR_RA, NOP, JR_RA, MOVE]
        found = find(code, possible={8, 10, 12}, table=[8, 10, 12])
        self.assertEqual(indexes(found.starts), {0})
        self.assertEqual(set(found.joined.values()), {"span"})
        self.assertEqual(found.unresolved, [])

    def test_code_between_the_switch_labels_is_joined(self) -> None:
        # Index 10 is no label of the table, but lies between two of them.
        code = switch_head(2) + [JR_RA, NOP, JR_RA, NOP, JR_RA, MOVE]
        found = find(code, possible={8, 10, 12}, table=[8, 12])
        self.assertEqual(indexes(found.starts), {0})

    def test_branches_join_in_both_directions(self) -> None:
        forward = [branch(3), NOP, JR_RA, NOP, JR_RA, MOVE]
        self.assertEqual(indexes(find(forward, possible={4}).starts), {0})
        backward = [MOVE, MOVE, JR_RA, NOP, branch(-4), NOP, JR_RA, NOP]
        self.assertEqual(indexes(find(backward, possible={4}).starts), {0})

    def test_delay_slot_is_joined(self) -> None:
        found = find([OPEN, MOVE, JR_RA, CLOSE, NOP, NOP], possible={3})
        self.assertEqual(found.joined, {BASE + 12: "slot"})

    def test_straight_line_code_is_joined(self) -> None:
        found = find([MOVE, NOP, MOVE, MOVE, JR_RA, NOP], possible={2})
        self.assertEqual(found.joined, {BASE + 8: "fall"})
        # The code after a branch that may not be taken runs on, too.
        found = find([MOVE, branch(-2), NOP, NOP, JR_RA, NOP], possible={4})
        self.assertEqual(found.joined, {BASE + 16: "fall"})

    def test_after_a_call_the_open_frame_decides(self) -> None:
        inside = [OPEN, SAVE_RA, call(BASE), NOP, MOVE, LOAD_RA, JR_RA, CLOSE]
        self.assertEqual(find(inside, possible={4}).joined, {BASE + 16: "frame"})
        # The callee may not return: another function can follow.
        for start in (OPEN, MOVE):
            tail = [SAVE_RA, LOAD_RA, JR_RA, CLOSE] if start == OPEN else [JR_RA, NOP]
            found = find([OPEN, SAVE_RA, call(BASE), NOP, start, *tail], possible={4})
            self.assertEqual(indexes(found.starts), {0, 4})

    def test_exception_handler_is_joined(self) -> None:
        code = [MOVE, MOVE, JR_RA, NOP, JR_RA, NOP]
        address = BASE + 16
        self.assertEqual(indexes(find(code, possible={4}).starts), {0, 4})
        found = find(code, possible={4}, exceptions=[(BASE + 4, address)])
        self.assertEqual(found.joined, {address: "span"})

    def test_exception_rows(self) -> None:
        end = 0xFFFFFFFF
        table = words(0x100, 0x108, 0x120, 0x108, 0x110, 0x118, end, end,
                      0x200, 0x208, 0x210, end, end)
        self.assertEqual(bounds.exception_rows(table),
                         [(0x100, 0x120), (0x108, 0x118), (0x200, 0x210)])


class SeparateTest(unittest.TestCase):
    def test_pointer_to_a_function_stays_a_start(self) -> None:
        code = [OPEN, MOVE, JR_RA, CLOSE, OPEN, MOVE, JR_RA, CLOSE]
        found = find(code, possible={4})
        self.assertEqual(indexes(found.starts), {0, 4})
        self.assertEqual(found.joined, {})

    def test_padding_after_a_return_does_not_run_on(self) -> None:
        found = find([MOVE, JR_RA, NOP, NOP, NOP, NOP, MOVE, JR_RA, NOP], possible={6})
        self.assertEqual(indexes(found.starts), {0, 6})
        # A tail jump, an endless loop and a system call end a function as well.
        for end in (call(BASE + 0x1000, 2), branch(-1, 0x1000), SYSCALL):
            found = find([MOVE, end, NOP, NOP, MOVE, MOVE, JR_RA, NOP], possible={4})
            self.assertEqual(indexes(found.starts), {0, 4})

    def test_certain_start_is_never_joined(self) -> None:
        # Hand-written code can run on or branch into a routine that others call.
        self.assertEqual(indexes(find([MOVE, MOVE, JR_RA, NOP], certain={2}).starts), {0, 2})
        crossing = [branch(3), NOP, JR_RA, NOP, JR_RA, MOVE]
        found = find(crossing, certain={4}, possible={4})
        self.assertEqual(indexes(found.starts), {0, 4})
        # Nor does the branch join what lies beyond the certain start.
        crossing = [branch(5), NOP, JR_RA, NOP, JR_RA, NOP, JR_RA, NOP]
        found = find(crossing, certain={4}, possible={6})
        self.assertEqual(indexes(found.starts), {0, 4, 6})

    def test_tail_jump_does_not_join(self) -> None:
        code = [MOVE, call(BASE + 16, 2), NOP, NOP, MOVE, MOVE, JR_RA, NOP]
        self.assertEqual(indexes(find(code, certain={4}, possible={4}).starts), {0, 4})

    def test_table_that_leaves_the_function_is_refused(self) -> None:
        code = switch_head(2) + [JR_RA, NOP, JR_RA, NOP, JR_RA, NOP]
        found = find(code, certain={10}, possible={8, 12}, table=[8, 12])
        self.assertEqual(indexes(found.starts), {0, 8, 10, 12})
        self.assertEqual(indexes(found.unresolved), {6})

    def test_plain_register_jump_has_no_labels(self) -> None:
        code = [0x8C840000, JR_A0, NOP, NOP, OPEN, MOVE, JR_RA, CLOSE]
        found = find(code, possible={4}, table=[4])
        self.assertEqual(indexes(found.starts), {0, 4})
        self.assertEqual(indexes(found.unresolved), {1})


class UnreferencedTest(unittest.TestCase):
    def test_unconnected_code_after_a_return_is_a_function(self) -> None:
        # The last one never returns, as an endless service loop does.
        code = [MOVE, JR_RA, NOP, NOP, OPEN, MOVE, branch(-2, 0x1000), NOP]
        found = find(code)
        self.assertEqual(indexes(found.found), {4})
        pieces = [row for row in inventory.rows(BASE, words(*code), found.starts, {BASE + 4})]
        self.assertEqual([row["start"] for row in pieces], [BASE, BASE + 16])
        self.assertEqual([row["status"] for row in pieces], ["bounded_candidate", "no_return"])

    def test_connected_or_unaligned_code_is_not(self) -> None:
        self.assertEqual(find([branch(3), NOP, JR_RA, NOP, JR_RA, MOVE]).found, set())
        self.assertEqual(find([JR_RA, NOP, NOP, JR_RA, NOP, NOP]).found, set())
        self.assertEqual(find([MOVE, ERET, MOVE, MOVE, JR_RA, NOP]).found, set())

    def test_unknown_computed_jump_blocks_new_starts(self) -> None:
        self.assertEqual(find([0x8C840000, JR_A0, NOP, NOP, MOVE, MOVE, JR_RA, NOP]).found, set())


class AcceptedTest(unittest.TestCase):
    def test_accepted_bodies_keep_their_bounds(self) -> None:
        # An accepted tail of a function stays cut, and is reported.
        code = [branch(3), NOP, JR_RA, NOP, JR_RA, MOVE]
        found = find(code, possible={4}, accepted=[(BASE + 16, 8)])
        self.assertEqual(indexes(found.starts), {0, 4})
        self.assertEqual(indexes(found.accepted_inside), {4})
        # An accepted body that holds two functions is not split.
        code = [JR_RA, NOP, JR_RA, NOP]
        self.assertEqual(indexes(find(code).starts), {0, 2})
        self.assertEqual(indexes(find(code, accepted=[(BASE, 16)]).starts), {0})
        # An accepted body that nothing refers to keeps its own start.
        self.assertEqual(indexes(find(code, accepted=[(BASE, 8), (BASE + 8, 8)]).starts), {0, 2})


class ExportTest(unittest.TestCase):
    def test_exported_code_symbols(self) -> None:
        origin = 0x300000
        header = [bounds.MAGIC, 0, 0, origin + 60, 2] + [0] * 10
        table = words(origin + 84, BASE + 8, 0, origin + 86, origin, 0)
        data = b"\0" * 16 + words(*header) + table + b"f\0g\0"
        section = {"name": ".sndata", "virtual_address": hex(origin), "file_offset": 16,
                   "size": len(data) - 16}
        self.assertEqual(bounds.exported([section], data, BASE, BASE + 64), {BASE + 8: "f"})
        self.assertEqual(bounds.exported([dict(section, file_offset=0)], data, BASE, BASE + 64), {})


class BootTableTest(unittest.TestCase):
    """The committed boot table; no game data."""

    @classmethod
    def setUpClass(cls) -> None:
        cls.rows = [(int(row["address"], 16), int(row["size"]), row)
                    for row in units.records(ROOT / "config/boot/units.tsv")]
        cls.by_start = {start: (size, row) for start, size, row in cls.rows}

    def test_units_do_not_overlap_and_cover_the_text(self) -> None:
        for (start, size, _row), (after, _size, _next) in zip(self.rows, self.rows[1:]):
            self.assertLessEqual(start + size, after)
        summary = json.loads((ROOT / "config/units_summary.json").read_text(encoding="utf-8"))
        text = json.loads((ROOT / "config/boot/summary.json").read_text(encoding="utf-8"))
        boot = summary["boot"]
        self.assertEqual(sum(size for _start, size, _row in self.rows), boot["code_bytes"])
        self.assertEqual(boot["code_bytes"] + boot["zero_padding_bytes"], text["text_bytes"])

    def test_accepted_bodies_are_whole_units(self) -> None:
        with (ROOT / "config/boot/bodies.tsv").open(encoding="utf-8", newline="") as handle:
            for row in csv.DictReader((line for line in handle if not line.startswith("#")),
                                      delimiter="\t"):
                size, unit = self.by_start[int(row["offset"], 0)]
                self.assertEqual((size, unit["source"]), (int(row["size"]), row["source"]))

    def test_known_functions(self) -> None:
        for start, end in ((0x133B10, 0x133B64), (0x1358C0, 0x1358EC), (0x143250, 0x14361C),
                           (0x146198, 0x148408), (0x1551A8, 0x1579BC), (0x191A60, 0x191B38)):
            self.assertEqual(self.by_start[start][0], end - start)
            self.assertEqual(self.by_start[start][1]["name"], f"func_{start:08X}")


if __name__ == "__main__":
    unittest.main()
