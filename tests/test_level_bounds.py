#!/usr/bin/env python3
"""Tests of the function bounds of the level modules, on synthetic modules."""

from __future__ import annotations

import json
import struct
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import code_intervals  # noqa: E402
import function_inventory as inventory  # noqa: E402
import function_units as units  # noqa: E402
import level_bounds as bounds  # noqa: E402
import rel  # noqa: E402

BASE = 0x80
NOP = 0
JR_RA = 0x03E00008
MOVE = 0x0080102D              # move $v0, $a0
OPEN = 0x27BDFFF0              # addiu $sp, $sp, -16
CLOSE = 0x27BD0010             # addiu $sp, $sp, 16
LUI = 0x3C040000               # lui $a0, 0
ADDIU = 0x24840000             # addiu $a0, $a0, 0


def at(index: int) -> int:
    return BASE + 4 * index


def branch(offset: int, opcode: int = 0x1040) -> int:
    """beqz $v0 (or 0x1000: b) over `offset` instructions from its delay slot."""
    return opcode << 16 | offset & 0xFFFF


def call(index: int, opcode: int = 3) -> int:
    """`jal`, or `j` with the opcode 2, to a word of the code."""
    return opcode << 26 | at(index) >> 2


def module(code: list[int], pointers: list[int] = (), pairs: list[tuple[int, int]] = (),
           symbols: dict[str, int] | None = None) -> bytes:
    """An SNR2 module: `code` at 0x80, then one data word per pointer.

    `pointers` holds word indexes of the code; `pairs` holds the word indexes of
    the `lui` and `addiu` of a built address; `symbols` maps names to addresses.
    Every jump of the code gets its relocation.
    """
    end = at(len(code))
    body = list(code) + [at(index) for index in pointers]
    names, records = b"", b""
    strings = at(len(body))
    for name, address in (symbols or {}).items():
        records += struct.pack("<IIHBB", strings + len(names), address, 0, 0, 0)
        names += name.encode("ascii") + b"\0"
    names += b"\0" * (-len(names) % 4)
    symbol_at = strings + len(names)
    packed_at = symbol_at + len(records)
    fixups = [(kind, at(index)) for pair in pairs for kind, index in zip((1, 0), pair)]
    fixups += [(2, at(index)) for index, word in enumerate(code) if word >> 26 in (2, 3)]
    fixups += [(3, end + 4 * index) for index in range(len(pointers))]
    stream = b"".join(struct.pack("<BI", kind, site) for kind, site in fixups) + bytes(5)
    header = [rel.MAGIC, symbol_at, 0, symbol_at, len(records) // 12, 0, 0, 0, 0, 0,
              BASE, packed_at + len(stream), 0, packed_at, 0]
    return (struct.pack("<15I", *header).ljust(BASE, b"\0")
            + struct.pack(f"<{len(body)}I", *body) + names + records + stream)


def pieces(code: list[int], accepted: list[tuple[int, int]] = (), **facts) -> list[tuple]:
    """(first word, words, kind) of every piece of the code that is not padding."""
    data = module(code, **facts)
    end = at(len(code))
    out = []
    for row in inventory.module_rows("LEVEL1.REL", data, end, accepted):
        if row["start"] >= end:
            continue
        for kind, left, right, _name in units.split_interval(
                data, row["start"], min(row["limit"], end), row["body_end"], ""):
            if kind != "padding":
                out.append(((left - BASE) // 4, (right - left) // 4, kind))
    return out


def rows(code: list[int], **facts) -> dict[int, dict]:
    data = module(code, **facts)
    return {(row["start"] - BASE) // 4: row
            for row in inventory.module_rows("LEVEL1.REL", data, at(len(code)))}


class StartTest(unittest.TestCase):
    def test_call_symbol_and_pointer_start_a_function(self) -> None:
        code = [call(2), NOP] + [MOVE, JR_RA, NOP, NOP] * 3
        found = rows(code, pointers=[6], symbols={"f": at(10)})
        self.assertEqual({start: row["evidence"] for start, row in found.items()},
                         {0: "interval_start", 2: "call", 6: "pointer", 10: "export"})

    def test_address_that_the_code_builds_starts_a_function(self) -> None:
        # A callback: only the lui/addiu pair of its caller names it.
        code = [LUI, ADDIU | at(6), JR_RA, NOP, NOP, NOP, MOVE, JR_RA, NOP, NOP]
        self.assertEqual(pieces(code, pairs=[(0, 1)]), [(0, 4, "function"), (6, 3, "function")])
        self.assertEqual(rows(code, pairs=[(0, 1)])[6]["evidence"], "address")

    def test_address_uses_the_carry_of_the_low_half(self) -> None:
        code = [NOP] * 0x2000 + [MOVE, JR_RA, NOP, NOP]
        code[:4] = [LUI | 1, ADDIU | at(0x2000) & 0xFFFF, JR_RA, NOP]
        self.assertEqual(at(0x2000) & 0xFFFF, 0x8080)
        self.assertEqual([piece[0] for piece in pieces(code, pairs=[(0, 1)])], [0, 0x2000])

    def test_address_of_a_label_is_not_a_start(self) -> None:
        # The branch over the return makes the address a label of the same function.
        code = [LUI, ADDIU | at(6), branch(3), NOP, JR_RA, NOP, MOVE, JR_RA, NOP, NOP]
        self.assertEqual(pieces(code, pairs=[(0, 1)]), [(0, 9, "function")])

    def test_tail_jump_starts_a_function(self) -> None:
        code = [MOVE, JR_RA, NOP, NOP, MOVE, call(0, 2), NOP, NOP, MOVE, JR_RA, NOP, NOP,
                call(8, 2), NOP]
        found = rows(code, symbols={"f": at(4), "g": at(12)})
        self.assertEqual(sorted(found), [0, 4, 8, 12])
        self.assertEqual(found[8]["evidence"], "jump")

    def test_jump_over_code_that_runs_on_is_a_label(self) -> None:
        # Hand-written: one arm jumps to the common tail, the other runs into it.
        code = [branch(3), NOP, call(5, 2), MOVE, MOVE, MOVE, JR_RA, NOP]
        self.assertEqual(pieces(code), [(0, 8, "function")])

    def test_unreferenced_code_after_a_return(self) -> None:
        code = [OPEN, MOVE, JR_RA, CLOSE, MOVE, JR_RA, NOP, NOP]
        self.assertEqual(pieces(code), [(0, 4, "function"), (4, 3, "function")])
        self.assertEqual(rows(code)[4]["status"], "unreferenced")

    def test_the_size_symbol_of_the_linker_is_not_a_start(self) -> None:
        code = [OPEN, MOVE, MOVE, JR_RA, CLOSE, NOP]
        self.assertEqual(pieces(code, symbols={"_dll_text_end": at(2)}), [(0, 5, "function")])
        self.assertEqual(len(pieces(code, symbols={"other": at(2)})), 2)

    def test_accepted_body_stays_whole(self) -> None:
        code = [LUI, ADDIU | at(4), JR_RA, NOP, MOVE, JR_RA, NOP, NOP]
        self.assertEqual(len(pieces(code, pairs=[(0, 1)])), 2)
        self.assertEqual(pieces(code, accepted=[(BASE, 28)], pairs=[(0, 1)]),
                         [(0, 7, "function")])


class EndTest(unittest.TestCase):
    def test_function_goes_on_after_its_last_return(self) -> None:
        # The loop closes behind the return: `b` back to the test.
        code = [MOVE, branch(3), NOP, JR_RA, NOP, branch(-6, 0x1000), MOVE, NOP]
        self.assertEqual(pieces(code), [(0, 7, "function")])

    def test_end_of_a_function_without_a_return(self) -> None:
        tail = [MOVE, call(4, 2), NOP, NOP, MOVE, JR_RA, NOP, NOP]
        self.assertEqual(rows(tail)[0]["body_end"], at(3))
        endless = [MOVE, branch(-2, 0x1000), NOP, NOP]
        self.assertEqual(rows(endless)[0]["body_end"], at(3))
        # A call that may not return proves nothing.
        self.assertIsNone(rows([MOVE, call(4), NOP, NOP, JR_RA, NOP])[0]["body_end"])

    def test_code_that_nothing_explains_stays_a_fragment(self) -> None:
        # Not aligned to 8 bytes: no function starts there.
        code = [MOVE, MOVE, MOVE, JR_RA, NOP, MOVE, JR_RA, NOP]
        self.assertEqual(units.split_interval(module(code), BASE, at(8), at(5), "f"),
                         [("function", at(0), at(5), "f"), ("fragment", at(5), at(8), "")])


class IntervalTest(unittest.TestCase):
    """The end of the code: the last jump, and the size that the linker left."""

    LAST_JUMP = 0x20            # word index: the function at 0x100 begins with a call

    def code(self, tail: int) -> list[int]:
        words = [NOP] * 0x80
        words[self.LAST_JUMP] = call(self.LAST_JUMP)
        words[tail:tail + 2] = [JR_RA, NOP]
        return words

    def test_functions_without_a_call_after_the_last_jump(self) -> None:
        tail = 0x42                                       # at 0x188
        data = module(self.code(tail), symbols={"_dll_text_end": at(tail + 2) - 0x100})
        self.assertEqual(code_intervals.text_end(data), at(tail + 2))
        self.assertEqual(code_intervals.code_end_from_relocations(data), 0x200)
        self.assertEqual(code_intervals.code_end_from_relocations(
            module(self.code(0x24))), 0x180)              # without the symbol

    def test_a_size_that_does_not_end_the_code_is_refused(self) -> None:
        for wrong in (4, -4):
            data = module(self.code(0x42), symbols={"_dll_text_end": at(0x44) - 0x100 + wrong})
            with self.assertRaises(ValueError):
                code_intervals.code_end_from_relocations(data)
        words = self.code(0x42)
        words[0x48] = MOVE
        data = module(words, symbols={"_dll_text_end": at(0x44) - 0x100})
        with self.assertRaises(ValueError):
            code_intervals.code_end_from_relocations(data)

    def test_modules_of_a_directory(self) -> None:
        with tempfile.TemporaryDirectory() as folder:
            for name in ("LEVEL2.REL", "FE.REL", "note.txt"):
                (Path(folder) / name).write_bytes(name.encode("ascii"))
            self.assertEqual(list(rel.module_files(Path(folder))),
                             [("FE.REL", b"FE.REL"), ("LEVEL2.REL", b"LEVEL2.REL")])


class LevelTableTest(unittest.TestCase):
    """The committed tables; no game data."""

    def test_units_and_padding_cover_the_code_intervals(self) -> None:
        summary = json.loads((ROOT / "config/units_summary.json").read_text(encoding="utf-8"))
        level = summary["levels"]
        rows = units.records(ROOT / "config/levels/units.tsv")
        self.assertEqual(sum(int(row["size"]) * int(row["placements"]) for row in rows),
                         level["code_bytes_by_placement"])
        intervals = units.records(ROOT / "config/levels/code_intervals.tsv")
        self.assertEqual(level["code_bytes_by_placement"] + level["zero_padding_bytes"],
                         sum(int(row["interval_bytes"]) for row in intervals))
        self.assertNotIn(code_intervals.TEXT_SIZE_SYMBOL, {row["name"] for row in rows})


if __name__ == "__main__":
    unittest.main()
