#!/usr/bin/env python3
"""Tests of the link of a whole module.  All data is synthetic.

The small program has two functions, an assembly routine, and behind the code a string, a
function pointer and a jump table.  The tests that run the linker need mips-linux-gnu-ld; the
others check its inputs and the tables of the module.
"""

from __future__ import annotations

import shutil
import struct
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import link_module as lm  # noqa: E402

LINKER = shutil.which("mips-linux-gnu-ld")
JAL, LUI, ADDIU, LW, JR, SYSCALL = 0x0C000000, 0x3C040000, 0x24840000, 0x8C850000, 0x03E00008, 0xC
ASSEMBLY = {8: {struct.pack("<2I", SYSCALL, JR)}}


def words(*values: int) -> bytes:
    return struct.pack(f"<{len(values)}I", *values)


def compiled(sections, symbols, relocs) -> bytes:
    """An object as the assembler writes it.

    sections: (name, contents); symbols: (name, value, size, info, section number); relocs:
    section name -> (offset, kind, symbol number).
    """
    strings, table = b"\0", b""
    for name, value, size, info, section in symbols:
        table += struct.pack("<IIIBBH", len(strings) if name else 0, value, size, info, 0, section)
        strings += name.encode() + b"\0" if name else b""
    rows = [("", 0, b"", 0, 0, 0)] + [(name, 1, data, 0, 0, 8) for name, data in sections]
    link = len(rows) + len(relocs)
    for number, (name, _data) in enumerate(sections, 1):
        if name in relocs:
            rows.append((".rel" + name, 9, b"".join(struct.pack("<II", at, symbol << 8 | kind)
                                                    for at, kind, symbol in relocs[name]),
                         link, number, 4))
    rows += [(".symtab", 2, table, link + 1, 1, 4), (".strtab", 3, strings, 0, 0, 1)]
    names = b"".join(row[0].encode() + b"\0" for row in rows) + b".shstrtab\0"
    rows.append((".shstrtab", 3, names, 0, 0, 1))
    body, headers = b"", b""
    for name, kind, data, linked, info, align in rows:
        headers += struct.pack("<10I", names.index(name.encode() + b"\0"), kind, 2, 0,
                               52 + len(body), len(data), linked, info, align, 0)
        body += data
    return b"\x7fELF\x01\x01\x01".ljust(16, b"\0") + struct.pack(
        "<HHIIIIIHHHHHH", 1, 8, 1, 0, 0, 52 + len(body), 0, 52, 0, 0, 40, len(rows),
        len(rows) - 1) + body + headers


class LinkTest(unittest.TestCase):
    """first (0x80, 32 bytes), zero words, second (0xA8, 8), assembly (0xB0, 8), data (0xB8)."""

    def setUp(self) -> None:
        self.first = [JAL, LUI, ADDIU, LUI, LW, LUI, ADDIU, JR]
        self.rodata = b"hi\0\0" + words(8, 16)
        self.symbols = [("", 0, 0, 0, 0), ("", 0, 0, 3, 1), ("", 0, 0, 3, 2),
                        ("first", 0, 32, 0x12, 1), ("second", 0, 0, 0x10, 0),
                        ("counter", 0, 0, 0x10, 0)]
        # A string, a word of data, and the jump table (behind the string in the object).
        self.first[6] |= 4
        self.relocs = {".text": [(0, 4, 4), (4, 5, 2), (8, 6, 2), (12, 5, 5), (16, 6, 5),
                                 (20, 5, 2), (24, 6, 2)],
                       ".rodata": [(4, 2, 1), (8, 2, 1)]}
        self.second = compiled([(".text", words(JR, 0))], [
            ("", 0, 0, 0, 0), ("", 0, 0, 3, 1), ("second", 0, 8, 0x12, 1)], {})
        code = [JAL | 0xA8 >> 2, LUI, ADDIU | 0xB8, LUI, LW | 0xBC, LUI, ADDIU | 0xC4, JR, 0, 0,
                JR, 0, SYSCALL, JR]
        self.image = bytes(0x80) + words(*code) + b"hi\0\0" + words(7, 0xA8, 0x88, 0x90)
        self.packed = {0x80: 4, 0x84: 5, 0x88: 6, 0x8C: 5, 0x90: 6, 0x94: 5, 0x98: 6,
                       0xC0: 2, 0xC4: 2, 0xC8: 2}
        self.named: dict = {}
        self.placements = [(0x80, 32, "first"), (0xA8, 8, "second")]

    def retail(self) -> lm.Retail:
        return lm.Retail("TEST.REL", self.image, 0, (0x80, 0xB8), self.image, 0, self.named,
                         self.packed, {"second": 0xA8})

    def object(self, name: str) -> bytes:
        if name == "second":
            return self.second
        return compiled([(".text", words(*self.first)), (".rodata", self.rodata)], self.symbols,
                        self.relocs)

    def plan(self) -> lm.Plan:
        plan = lm.Plan(self.retail(), [(at, lm.read_object(self.object(name), size))
                                       for at, size, name in self.placements])
        plan.build()
        return plan

    def refused(self, text: str) -> None:
        plan = self.plan()
        lm.prepare(plan, ASSEMBLY)
        problems = plan.problems + lm.check_tables(plan)
        self.assertTrue(any(text in problem for problem in problems), problems)

    def link(self) -> tuple:
        with tempfile.TemporaryDirectory() as folder:
            rows = []
            for at, size, name in self.placements:
                (Path(folder) / f"{name}.o").write_bytes(self.object(name))
                rows.append({"offset": hex(at), "size": str(size), "source": f"src/{name}.c"})
            lm.cached_object.cache_clear()
            return lm.link_program(self.retail(), rows, ASSEMBLY, Path(folder), LINKER,
                                   Path(folder))

    # The inputs -----------------------------------------------------------

    def test_the_plan_of_a_right_module(self) -> None:
        plan = self.plan()
        link = lm.prepare(plan, ASSEMBLY)
        self.assertEqual(plan.problems + lm.check_tables(plan), [])
        self.assertEqual(plan.defines, {"first": 0x80, "second": 0xA8})
        self.assertEqual(plan.measured, {"counter": 0xBC})
        self.assertEqual(plan.constants, {0xB8: (b"hi\0", []),
                                          0xC4: (words(8, 16), [(0, 0x80, 8), (4, 0x80, 16)])})
        self.assertEqual({name: link.counts[name] for name in (
            "source code", "source constants", "original assembly", "source jump table entries",
            "zero bytes between functions", "function pointers in the data")},
            {"source code": 40, "source constants": 11, "original assembly": 8,
             "source jump table entries": 2, "zero bytes between functions": 8,
             "function pointers in the data": 1})
        # Only the function behind more zero words than its alignment asks for has a fixed start.
        self.assertEqual(link.counts["starts given by the script"], 1)

    def test_a_missing_source_is_not_filled_from_the_disc(self) -> None:
        self.placements = self.placements[:1]
        self.refused("0xA8: code without a source")

    def test_a_routine_of_the_list_only(self) -> None:
        self.image = self.image[:0xB0] + words(SYSCALL + 0x40) + self.image[0xB4:]
        self.refused("0xB0: code without a source")

    def test_one_address_for_each_name(self) -> None:
        self.symbols[5] = ("second", 0, 0, 0x10, 0)
        self.symbols[4] = ("other", 0, 0, 0x10, 0)
        self.relocs[".text"][1:3] = [(4, 5, 4), (8, 6, 4)]
        self.refused("other: at 0xA8, 0xB8")

    def test_one_definition_for_each_name(self) -> None:
        self.symbols[3] = ("second", 0, 32, 0x12, 1)
        self.symbols[4] = ("elsewhere", 0, 0, 0x10, 0)
        self.refused("second: defined at 0x80 and at 0xA8")

    def test_the_tables_of_the_module(self) -> None:
        del self.packed[0x80]
        self.symbols[4] = ("second", 0, 0, 0x10, 0)
        self.refused("1 relocations not in the module: 0x80")

    def test_a_relocation_that_the_objects_do_not_have(self) -> None:
        self.packed[0x9C] = 4
        self.refused("1 relocations missing: 0x9C")

    def test_a_bound_of_the_original_linker_is_a_number(self) -> None:
        for site in (0x8C, 0x90):
            del self.packed[site]
        plan = self.plan()
        counts = lm.prepare(plan, ASSEMBLY).counts
        self.assertEqual(plan.problems + lm.check_tables(plan), [])
        self.assertEqual(counts["bounds of the sections, given as numbers"], 1)

    def test_an_import_has_the_name_and_the_addend_of_the_module(self) -> None:
        del self.packed[0x80]
        self.named = {0x80: ("printf", 4, 0)}
        self.refused("1 imports differ: 0x80")
        self.symbols[4] = ("printf", 0, 0, 0x10, 0)
        self.image = self.image[:0x80] + words(JAL) + self.image[0x84:]
        plan = self.plan()
        lm.prepare(plan, ASSEMBLY)
        self.assertEqual(plan.problems + lm.check_tables(plan), [])

    def test_an_exported_function_lies_where_the_module_says(self) -> None:
        self.symbols[3] = ("second", 0, 32, 0x12, 1)
        self.symbols[4] = ("other", 0, 0, 0x10, 0)
        self.second = self.second.replace(b"second", b"sixths")
        self.refused("second is exported at 0xA8")

    def test_an_exported_function_has_a_source_of_that_name(self) -> None:
        plan = self.plan()
        plan.retail.exports["third"] = 0x80
        self.assertEqual(lm.check_tables(plan),
                         ["TEST.REL: no source names the function third at 0x80"])

    def test_objects_that_hold_something_else(self) -> None:
        with self.assertRaisesRegex(ValueError, "less code"):
            lm.read_object(self.second, 16)
        with self.assertRaisesRegex(ValueError, "more code"):
            lm.read_object(self.object("first"), 16)
        with self.assertRaisesRegex(ValueError, "not a 32-bit"):
            lm.read_object(b"\x7fELF\x02", 0)

    def test_an_address_in_the_data_of_a_startup_object(self) -> None:
        data = compiled([(".text", words(LUI, ADDIU | 0x14, JR, 0)), (".data", bytes(24))], [
            ("", 0, 0, 0, 0), ("", 0, 0, 3, 2), ("start", 0, 16, 0x12, 1),
            ("one", 0, 16, 0x11, 2), ("two", 16, 0, 0, 2)], {".text": [(0, 5, 1), (4, 6, 1)]})
        item = lm.read_object(data, 16)
        self.assertEqual(item.statics, (("one", 16), ("two", 8)))
        self.assertEqual({reloc.name for reloc in item.relocs}, {"two"})
        self.assertEqual(struct.unpack_from("<I", item.text, 4)[0], ADDIU | 4)

    # The linker -----------------------------------------------------------

    @unittest.skipUnless(LINKER, "no mips-linux-gnu-ld")
    def test_the_linked_module_is_the_retail(self) -> None:
        counts, problems, digest = self.link()
        self.assertEqual(problems, [])
        self.assertEqual(digest.split(), [lm.hashlib.sha256(self.image).hexdigest(),
                                          lm.hashlib.sha1(self.image).hexdigest()])
        self.assertEqual(counts["disc data"], len(self.image) - 0xB8 - 11)

    @unittest.skipUnless(LINKER, "no mips-linux-gnu-ld")
    def test_errors_that_only_the_link_shows(self) -> None:
        self.first[7] ^= 1 << 21                                # one bit of the code
        self.assertIn("1 words differ from the retail: 0x9C", self.link()[1][0])
        self.first[7] ^= 1 << 21
        self.rodata = b"ho" + self.rodata[2:]                   # one letter of the string
        self.assertIn("1 words differ from the retail: 0xB8", self.link()[1][0])
        self.rodata = b"hi\0\0" + words(12, 16)                 # one entry of the jump table
        self.assertIn("1 words differ from the retail: 0xC4", self.link()[1][0])
        self.rodata = b"hi\0\0" + words(8, 16)
        self.symbols[4] = ("first", 0, 0, 0x10, 0)              # a call to another function
        self.assertIn("1 words differ from the retail: 0x80", self.link()[1][0])


if __name__ == "__main__":
    unittest.main()
