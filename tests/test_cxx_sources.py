#!/usr/bin/env python3
"""Tests of the rules for C++ sources (.cc) and of the start-up object comparison.

All data is synthetic: a small object is written as an ELF, and the retail
side is a few words that it links to.
"""

from __future__ import annotations

import contextlib
import io
import json
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import build  # noqa: E402
import function_units as fu  # noqa: E402
import gen_progress_report as report  # noqa: E402
import placement_gate  # noqa: E402
import placement_table  # noqa: E402
import startup_object as so  # noqa: E402
from c_source_policy import policy_errors  # noqa: E402

JR_RA, NOP = 0x03E00008, 0
LABEL = ("static void __static_initialization_and_destruction_0(int initialize, int priority) "
         '__asm__("func_L01_000100");\n')


class SourceNameTest(unittest.TestCase):
    PROFILES = {"plus"}

    def problems(self, sources, on_disk=()):
        return fu.source_problems(sources, self.PROFILES, set(on_disk) | set(sources))

    def test_language_and_profile_agree(self) -> None:
        self.assertEqual(self.problems({"src/a.c": "pinned:-O2", "src/b.cc": "plus:-O2"}), [])
        self.assertIn("names no cc1plus", self.problems({"src/b.cc": "pinned:-O2"})[0])
        self.assertIn("names no cc1plus", self.problems({"src/b.cc": ""})[0])
        self.assertIn("is a C++ one", self.problems({"src/a.c": "plus:-O2"})[0])

    def test_a_unit_has_one_source(self) -> None:
        found = self.problems({"src/a.cc": "plus"}, {"src/a.c"})
        self.assertEqual(len(found), 1)
        self.assertIn("one source per unit", found[0])
        self.assertIn("one source per unit",
                      self.problems({"src/a.c": "pinned", "src/a.cc": "plus"})[0])

    def test_pinned_cxx_profiles(self) -> None:
        self.assertEqual(fu.cxx_profiles(), {"linelabels-cxx", "linelabels-start-cxx", "sdk991111-cxx",
                                              "prodg2953-game-cxx", "prodg2952-cxx+ee-sdk-as"})
        toolchain = json.loads(fu.TOOLCHAIN.read_text(encoding="utf-8"))
        for item in toolchain["profiles"]:
            if item["id"] in fu.cxx_profiles():
                self.assertNotIn("cc1_sha256", item["toolchain"])
                self.assertNotIn("-g", item["flags"]["cc1plus"])
        for name in ("cxx-startup.patch", "cxx-anon-struct.patch", "linelabels-start.patch"):
            self.assertTrue((ROOT / "docs/toolchains" / name).is_file())

    def test_the_report_names_the_source_of_the_table(self) -> None:
        row = {"home": "shared", "file": "A", "name": "A", "kind": "function", "size": "8",
               "placements": "1", "matched_placements": "1", "source": "src/levels/shared/A.cc"}
        with mock.patch.object(report, "read_tsv", return_value=[row]):
            self.assertEqual(report.level_units()[0]["metadata"]["source_path"], row["source"])


class DefinitionTest(unittest.TestCase):
    def test_special_member_has_the_symbol_of_its_class(self) -> None:
        text = "class Unit { public: Unit(); ~Unit(); };\n%s\n{\n    Unit::Unit(1);\n}\n"
        self.assertEqual(fu.special_member(text % "Unit::Unit()", "a.cc"), "__4Unit")
        self.assertEqual(fu.special_member(text % "Unit::~Unit()", "a.cc"), "_$_4Unit")
        self.assertEqual(fu.special_member(text % "void Unit::Run()", "a.cc"), "")
        self.assertEqual(fu.special_member(text % "Unit::Unit()", "a.c"), "")

    def test_extern_c_block_is_top_level_in_cxx_only(self) -> None:
        text = ('extern "C" {\ntypedef struct { int a; } S;\nstatic int g(int a) { return a; }\n'
                "int f(int a) { if (a) { return g(a); } return 0; }\n}\nint h(void) { return 0; }\n")
        self.assertEqual(fu.definitions(text, True),
                         [(True, "g"), (False, "f"), (False, "h")])
        self.assertEqual(fu.definitions(text), [(False, "h")])
        self.assertEqual(fu.defined_names('extern "C" int f(int a)\n{\n    return a;\n}\n', True),
                         {"f"})

    def test_startup_name(self) -> None:
        self.assertEqual(fu.startup_name("struct A { int a; };\n" + LABEL), "func_L01_000100")
        self.assertEqual(fu.startup_name("/* " + LABEL + " */"), "")
        self.assertEqual(fu.startup_name('extern "C" {\n' + LABEL + "}\n"), "")
        self.assertEqual(fu.startup_name(LABEL + LABEL), "")
        self.assertEqual(fu.startup_name(LABEL.replace("static void", "void")), "")
        self.assertEqual(fu.startup_name(LABEL.replace("_destruction_0", "_destruction_1")), "")


class StartupPolicyTest(unittest.TestCase):
    """The label rule already accepts the declaration; it accepts nothing more."""

    def test_the_labelled_declaration_is_accepted(self) -> None:
        self.assertEqual(policy_errors("struct A { A(); };\n" + LABEL + "A a;\n"), [])

    def test_other_forms_are_refused(self) -> None:
        for source in (
            'extern "C" {\n' + LABEL + "}\n",
            "void f() {\n" + LABEL + "}\n",
            LABEL.replace("__asm__(", "__asm__ __volatile__("),
            LABEL.replace("func_L01_000100", "func_L01_000100; nop"),
            LABEL.replace(";", " { }"),
            '__asm__("func_L01_000100");\n',
            LABEL.replace("int initialize", 'register int initialize'),
        ):
            with self.subTest(source=source):
                self.assertTrue(policy_errors(source))

    def test_a_label_form_that_is_an_asm_statement(self) -> None:
        """Forms that the compiler reads as an asm statement and that look like a label."""
        for source in (
            'extern "C" int f(int a) <% asm("nop"); return a; %>\n',
            'int f(int a) { return a; }\n__extension__ __extension__ asm("nop");\n',
        ):
            with self.subTest(source=source):
                self.assertTrue(policy_errors(source))
        self.assertEqual(policy_errors('__extension__ extern int a __asm__("b");\n'
                                       'const char *t = "<%d%>";\n'), [])

    def test_attribute_strings(self) -> None:
        """The compiler copies these strings into the assembly as they stand."""
        for good in ('section(".data")', '__section__ (".sdata"), aligned(8)', 'alias("f")',
                     'aligned(16)'):
            with self.subTest(good=good):
                self.assertEqual(policy_errors(f"extern int a __attribute__(({good}));\n"), [])
        for bad in (r'section(".data\n\tori $2,$2,1\n")', r'alias("f\n\tori $2,$2,1")',
                    r'section((".data\n\tnop"))', r'section(".data" "\n\tnop")',
                    'section(".text")', 'aligned(8), __section__(".text.f")',
                    r'section(1 ? ".data\n\tnop" : "")'):
            with self.subTest(bad=bad):
                self.assertTrue(policy_errors(f"extern int a __attribute__(({bad}));\n"))


class CompilerTest(unittest.TestCase):
    PROFILES = {"plus": {"cpp": "x", "cc1plus": "p", "as": "a", "flags": "-O2", "work": "w"},
                "plain": {"cpp": "x", "cc1": "c", "as": "a", "flags": "-O2", "work": "w"}}

    def test_harness_gets_the_cxx_compiler(self) -> None:
        options = placement_table.harness_options("a.cc", "plus:-O2 -G0", self.PROFILES)
        self.assertEqual(options[options.index("--cc1") + 1], "p")
        both = {"both": {**self.PROFILES["plain"], "cc1plus": "p"}}
        options = placement_table.harness_options("a.c", "both", both)
        self.assertEqual(options[options.index("--cc1") + 1], "c")

    def test_the_harness_never_gets_the_compiler_of_the_other_language(self) -> None:
        for source, cell in (("a.c", "plus:-O2"), ("a.cc", "plain:-O2"), ("a.cc", "unknown")):
            with self.subTest(source=source, cell=cell), \
                    self.assertRaisesRegex(ValueError, "names no cc1"):
                placement_table.harness_options(source, cell, self.PROFILES)

    def compile(self, suffix, cell, pinned=None, text="int a;\n"):
        with tempfile.TemporaryDirectory() as directory:
            source = Path(directory) / f"unit{suffix}"
            source.write_text(text, encoding="utf-8")
            return build.compile_source(source, source.name, cell, self.PROFILES, pinned)

    def test_the_profile_must_fit_the_language(self) -> None:
        pinned = {"cpp": "x", "cc1": "c", "as": "a", "flags": "-O2"}
        with self.assertRaisesRegex(ValueError, "names no cc1plus"):
            self.compile(".cc", "plain")
        with self.assertRaisesRegex(ValueError, "names no cc1plus"):
            self.compile(".cc", "unknown", pinned)
        with self.assertRaisesRegex(ValueError, "names no cc1"):
            self.compile(".c", "plus")
        with self.assertRaisesRegex(ValueError, "no compiler profile"):
            self.compile(".cc", "unknown")
        with self.assertRaisesRegex(ValueError, "assembly"):
            self.compile(".cc", "plus", text='void f() { asm("nop"); }\n')

    def test_commands(self) -> None:
        commands = []

        def run(command, cwd, **_options):
            commands.append(command)
            if command[-1].endswith(".s"):
                (cwd / "unit.o").write_bytes(b"object")
            return mock.Mock(returncode=0)

        with mock.patch.object(build.subprocess, "run", run):
            self.assertEqual(self.compile(".cc", "plus:-O2 -G0"), b"object")
            self.assertEqual(self.compile(".c", "plain:-O2 -G0"), b"object")
        self.assertEqual(commands, [
            ["x", "-lang-c++", "unit.cc"], ["p", "-quiet", "-O2", "-G0", "unit.i", "-o", "unit.s"],
            ["a", "-o", "unit.o", "unit.s"],
            ["x", "unit.c"], ["c", "-quiet", "-O2", "-G0", "unit.i", "-o", "unit.s"],
            ["a", "-o", "unit.o", "unit.s"]])


# --------------------------------------------------------------------------
# Start-up objects
# --------------------------------------------------------------------------

def elf(sections, symbols, relocs) -> bytes:
    """A relocatable ELF: sections (name, type, flags, bytes or size), symbols
    (name, value, size, type, section), relocations of section 1."""
    strings = b"\0"
    table = b""
    for name, value, size, kind, section in symbols:
        table += struct.pack("<IIIBBH", len(strings) if name else 0, value, size, kind, 0, section)
        strings += name.encode() + b"\0" if name else b""
    rel = b"".join(struct.pack("<II", site, symbol << 8 | kind) for site, kind, symbol in relocs)
    rows = [("", 0, 0, b"", 0, 0)] + [(*item, 0, 0) for item in sections]
    count = len(rows)
    rows += [(".rel.text", 9, 0, rel, count + 1, 1), (".symtab", 2, 0, table, count + 2, 0),
             (".strtab", 3, 0, strings, 0, 0)]
    names = b"".join(row[0].encode() + b"\0" for row in rows) + b".shstrtab\0"
    rows.append((".shstrtab", 3, 0, names, 0, 0))
    body, headers = b"", b""
    for name, kind, flags, data, link, info in rows:
        size = data if isinstance(data, int) else len(data)
        headers += struct.pack("<10I", names.index(name.encode() + b"\0") if name else
                               names.index(b"\0"), kind, flags, 0, 52 + len(body), size, link,
                               info, 4, 0)
        body += b"" if isinstance(data, int) else data
    head = b"\x7fELF\x01\x01\x01".ljust(16, b"\0") + struct.pack(
        "<HHIIIIIHHHHHH", 1, 8, 1, 0, 0, 52 + len(body), 0, 52, 0, 0, 40, len(rows), len(rows) - 1)
    return head + body + headers


class LocalNameTest(unittest.TestCase):
    def test_a_description_with_tag_and_address_is_a_local_name(self) -> None:
        for name, tag, address in (("D_L01_254B30", "L01", "254B30"),
                                   ("func_00113B68", None, "00113B68"),
                                   ("soundTable_L03_3D5AF0", "L03", "3D5AF0"),
                                   ("sound_table_FE_0D1A58", "FE", "0D1A58")):
            self.assertEqual(so.LOCAL_NAME.match(name).groups(), (tag, address))

    def test_a_description_without_a_tag_or_an_address_is_not(self) -> None:
        for name in ("soundTable", "soundTable_3D5AF0", "soundTable_L03", "Sound_L03_3D5AF0"):
            self.assertIsNone(so.LOCAL_NAME.match(name))


class StartupObjectTest(unittest.TestCase):
    """An initializer of 40 bytes at 0x100, two objects, a constructor and the caller."""

    OFFSET, SIZE = 0x100, 40
    HI16, LO16, CALL = 5, 6, 4

    def setUp(self) -> None:
        # Symbols: 1 = .data, 2 = .text, 3 = memset, then the named ones.
        self.text = [0x3C020000, 0x24420000, 0x3C030000, 0x24630010, 0x0C000000, NOP,
                     0x0C000000 | 40 >> 2, NOP, JR_RA, NOP,
                     JR_RA, NOP,
                     0x0C000000, NOP, JR_RA, NOP]
        self.relocs = [(0, self.HI16, 1), (4, self.LO16, 1), (8, self.HI16, 1),
                       (12, self.LO16, 1), (16, self.CALL, 3), (24, self.CALL, 2),
                       (48, self.CALL, 2)]
        self.symbols = [("", 0, 0, 0, 0), ("", 0, 0, 3, 2), ("", 0, 0, 3, 1),
                        ("memset", 0, 0, 0, 0),
                        ("__gnu_compiled_cplusplus", 0, 0, 0, 1),
                        ("D_L01_00000800", 0, 16, 1, 2), ("D_L01_00000810", 16, 8, 1, 2),
                        ("func_L01_000100", 0, 40, 2, 1), ("__3Foo", 40, 8, 2, 1),
                        ("_GLOBAL_$I$D_L01_00000800", 48, 16, 2, 1)]
        self.data = 24
        self.extra: list[tuple] = []
        # The retail module holds the same code, linked.
        words = [0] * 0x400
        words[0x40:0x50] = [0x3C020000, 0x24420800, 0x3C030000, 0x24630810, 0x0C000000, NOP,
                            0x0C000000 | 0x128 >> 2, NOP, JR_RA, NOP, JR_RA, NOP,
                            0x0C000000 | 0x100 >> 2, NOP, JR_RA, NOP]
        self.words = words
        self.retail_relocs = {
            0x100: (False, 5, "", 0), 0x104: (False, 6, "", 0), 0x108: (False, 5, "", 0),
            0x10C: (False, 6, "", 0), 0x110: (True, 4, "memset", 0), 0x118: (False, 4, "", 0),
            0x130: (False, 4, "", 0)}
        self.exports = {"g_next": 0x818}
        self.tag = "L01"

    def object(self) -> so.Object:
        text = struct.pack(f"<{len(self.text)}I", *self.text)
        return so.read_object(elf([(".text", 1, 6, text), (".data", 8 if isinstance(
            self.data, int) else 1, 3, self.data), *self.extra], self.symbols, self.relocs))

    def compare(self) -> so.Result:
        retail = so.Retail(self.tag, struct.pack("<1024I", *self.words), 0x1000,
                           self.retail_relocs, self.exports)
        return so.compare(self.object(), retail, self.OFFSET, self.SIZE)

    def refused(self, text: str) -> None:
        problems = self.compare().problems
        self.assertTrue(any(text in item for item in problems), problems)

    def symbol(self, old_name: str, **changes) -> None:
        fields = ("name", "value", "size", "type", "section")
        for index, item in enumerate(self.symbols):
            if item[0] == old_name:
                self.symbols[index] = tuple(changes.get(key, old)
                                            for key, old in zip(fields, item))
                return
        self.fail(old_name)

    def test_accepted(self) -> None:
        self.assertTrue(so.is_startup(self.object()))
        result = self.compare()
        self.assertEqual((result.problems, result.notes), ([], []))
        self.assertEqual(result.linked, struct.pack("<10I", *self.words[0x40:0x4A]))

    def test_zero_bytes_are_as_good_as_bss(self) -> None:
        self.data = bytes(24)
        self.assertEqual(self.compare().problems, [])

    def test_an_ordinary_object_is_not_a_startup_object(self) -> None:
        self.symbol("__gnu_compiled_cplusplus", name="gcc2_compiled.")
        self.assertFalse(so.is_startup(self.object()))

    def test_another_module_gives_its_own_addresses(self) -> None:
        self.tag = "L02"
        self.words[0x41], self.words[0x43] = 0x24420900, 0x24630910
        self.exports = {"g_next": 0x918}
        self.assertEqual(self.compare().problems, [])
        self.words[0x43] = 0x24630908                 # the second object inside the first
        self.refused("run into the next object")

    def test_wrong_word(self) -> None:
        self.text[0] += 0x10000
        self.refused("word(s) of the initializer differ")

    def test_object_at_another_address(self) -> None:
        self.symbol("D_L01_00000800", name="D_L01_00000804")
        self.refused("word(s) of the initializer differ")
        self.symbol("D_L01_00000804", name="D_L01_00000800")
        self.symbol("D_L01_00000810", name="D_L01_00000814")
        self.refused("D_L01_00000814: an object of the file that the initializer does not touch")

    def test_object_with_an_unknown_name(self) -> None:
        self.symbol("D_L01_00000800", name="table")
        self.refused("table+0x0 is not what the retail names here")

    def test_object_with_the_tag_of_another_module(self) -> None:
        # Such a name takes any address: the retail code would confirm itself.
        self.symbol("D_L01_00000800", name="D_L05_00000ABC")
        self.refused("D_L05_00000ABC: an object with the tag of another module")

    def test_reference_with_the_tag_of_another_module(self) -> None:
        self.symbol("memset", name="func_L01_000700")
        self.words[0x44] = 0x0C000000 | 0x700 >> 2
        self.retail_relocs[0x110] = (False, 4, "", 0)
        self.assertEqual(self.compare().problems, [])
        self.symbol("func_L01_000700", name="func_L05_000ABC")
        self.refused("func_L05_000ABC: a reference with the tag of another module")

    def test_the_object_defines_the_unit_of_its_file(self) -> None:
        obj = self.object()
        self.assertEqual(so.misnamed(obj, "func_L01_000100"), "")
        self.assertIn("and not the unit func_L01_000200", so.misnamed(obj, "func_L01_000200"))
        self.assertIn("not the unit __3Foo", so.misnamed(obj, "__3Foo"))
        row = {"source": "a", "offset": "0x100", "size": "40"}
        with mock.patch.object(build, "compile_source", return_value=obj.data):
            result = so.measure(Path("m"), row, Path("func_L01_000200.cc"), {})
        self.assertIn("and not the unit func_L01_000200", result.problems[0])

    def test_relocations_agree_both_ways(self) -> None:
        self.retail_relocs[0x114] = (False, 6, "", 0)
        self.refused("the object has none")
        del self.retail_relocs[0x114], self.retail_relocs[0x110]
        self.refused("the retail has no relocation")
        self.retail_relocs[0x110] = (True, 4, "memcpy", 0)
        self.refused("memset")

    def test_initializer_of_another_size(self) -> None:
        with mock.patch.object(self, "SIZE", 44):
            self.refused("the initializer is 40 bytes, the unit is 44")

    def test_initialized_data(self) -> None:
        self.data = bytes(20) + b"\1\0\0\0"
        self.refused("initialized data")

    def test_other_sections(self) -> None:
        self.extra = [(".rodata", 1, 2, bytes(8))]
        self.refused(".rodata")

    def test_further_function(self) -> None:
        self.symbol("__3Foo", name="helper__Fv")
        self.refused("a further function")

    def test_code_without_a_function(self) -> None:
        self.text += [JR_RA, NOP]
        self.refused("in no function")

    def test_constructor_that_differs(self) -> None:
        self.words[0x4B] = 1
        self.refused("the code behind the initializer differs")

    def test_untouched_object(self) -> None:
        self.data = 32
        self.symbols.append(("D_L01_00000818", 24, 8, 1, 2))
        self.refused("does not touch")

    def test_data_without_an_object(self) -> None:
        self.data = 40
        self.refused("belongs to no object")

    def test_common_symbol(self) -> None:
        self.symbols.append(("spare", 4, 4, 1, so.SHN_COMMON))
        self.refused("a common symbol")

    def test_low_half_without_the_high_half_of_its_object(self) -> None:
        self.text[2] = self.words[0x42] = NOP
        del self.relocs[2], self.retail_relocs[0x108]
        self.text[3], self.words[0x43] = 0x24430014, 0x24430814   # addiu v1, v0: the first one
        self.refused("its high half is missing")

    def test_the_caller_may_stand_elsewhere(self) -> None:
        self.words[0x60:0x64], self.words[0x4C:0x50] = self.words[0x4C:0x50], [1, 2, 3, 4]
        self.retail_relocs[0x180] = self.retail_relocs.pop(0x130)
        self.assertEqual(self.compare().problems, [])
        self.words[0x70], self.retail_relocs[0x1C0] = self.words[0x60], (False, 4, "", 0)
        self.refused("at 2 places")
        del self.retail_relocs[0x1C0], self.retail_relocs[0x180]
        self.refused("at 0 places")

    def test_size_against_the_retail_data(self) -> None:
        self.exports["g_inside"] = 0x808
        self.refused("run over the retail symbol at 0x808")
        del self.exports["g_inside"]
        self.words[0x80C // 4] = 1
        self.refused("the retail data is not zero")
        self.words[0x80C // 4] = 0
        self.retail_relocs[0x804] = (False, 2, "", 0)
        self.refused("the retail data is not zero")

    def test_object_too_small(self) -> None:
        self.exports = {"g_next": 0x830}
        self.refused("nothing in the module refers to the 24 bytes behind")
        # Something else of the module begins or lies there: the size stays open.
        self.exports["g_base"] = 0xF00
        self.retail_relocs[0x200] = (True, 2, "g_base", 0x820 - 0xF00)
        result = self.compare()
        self.assertEqual(result.problems, [])
        self.assertIn("does not confirm its size of 8 bytes", result.notes[0])

    def test_object_too_large(self) -> None:
        self.data = 40
        self.symbol("D_L01_00000810", size=24)
        self.refused("run over the retail symbol at 0x818")


class PlacementGateTest(unittest.TestCase):
    """Every placement of a start-up source is measured, and a problem fails the gate."""

    def gate(self, results) -> tuple[int, str, int]:
        rows = [{"module": f"LEVEL{n}.REL", "offset": "0x100", "size": "40",
                 "source": "tests/test_cxx_sources.py", "profile": "plus"} for n in (1, 2)]
        intervals = [{"module": row["module"], "start": "0x80", "end_exclusive": "0x1000"}
                     for row in rows]
        output = io.StringIO()
        with mock.patch.object(placement_gate, "join", side_effect=[rows, []]), \
                mock.patch.object(placement_gate, "records", return_value=intervals), \
                mock.patch.object(placement_gate.startup_object, "measure",
                                  side_effect=results) as measure, \
                mock.patch.object(placement_gate.subprocess, "run",
                                  side_effect=AssertionError("the harness was asked")), \
                mock.patch.object(sys, "argv", ["gate", "--modules", "m", "--bounds", "b",
                                                "--harness", "h"]), \
                contextlib.redirect_stdout(output):
            return placement_gate.main(), output.getvalue(), measure.call_count

    def test_all_placements(self) -> None:
        good = so.Result(object_sha256="a", notes=["x: size open"])
        self.assertEqual(self.gate([good, good])[::2], (0, 2))
        self.assertIn("note: x: size open", self.gate([good, good])[1])
        status, output, _count = self.gate([good, so.Result(["x: a wrong size"])])
        self.assertEqual(status, 1)
        self.assertIn("LEVEL2.REL 0x100: x: a wrong size", output)


if __name__ == "__main__":
    unittest.main()
