"""Disc-free checks of the data catalogue, its declarations, the layouts and the measurements."""
import contextlib
import io
import json
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import data_in_c as d  # noqa: E402
import elf  # noqa: E402
import gen_progress_report as report  # noqa: E402
import versions  # noqa: E402
from level_names import LEVEL_NAMES, MODULE_DIRS  # noqa: E402

find_pointers = d.pointers
inputs = d.inputs


class DataTests(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.home = Path(directory.name)
        self.replace("ROOT", self.home)
        self.types, _ = d.layouts()
        self.a = d.Place("us", "LEVEL1.REL", 128, 4)
        self.b = d.Place("us", "LEVEL2.REL", 256, 8)
        self.c = d.Place("us", "FE.REL", 132, 4)
        self.groups = {"D_L01_00000080": [self.a, self.b], "D_FE_00000084": [self.c]}
        self.data = {self.a: b"abc\0", self.b: b"letters\0", self.c: bytes(4)}
        self.uses = {"D_L01_00000080": [("text", "Draw__5Titlev.c", "char[]")], "D_FE_00000084": [("ptr", "func_FE_0000A0.c", "void *")]}
        self.replace("inputs", lambda groups, evidence=False, partial=False: (self.data, self.uses))
        self.replace("pointers", lambda groups, data: ({}, set()))
        self.replace("TOPIC_LIMIT", 1)
        self.menu = self.home / "src/data/shared/title.c"
        self.table = self.home / d.TABLE

    def replace(self, name, value):
        patcher = patch.object(d, name, value)
        patcher.start()
        self.addCleanup(patcher.stop)

    def edit(self, **changes):
        options = dict(command="set", labels=["D_L01_00000080"], name=None, type=None, comment=None)
        d.edit(SimpleNamespace(**(options | changes)), self.groups, self.types)

    def test_split_set_rewrite_and_repeat(self):
        d.split(self.groups, self.types)
        self.assertIn("char D_L01_00000080[]", self.menu.read_text())
        self.assertIn("u32 D_FE_00000084[1] = {0}", (self.home / "src/data/frontend/unnamed.c").read_text())
        self.edit(name="messages", type="u8", comment="Menu messages.")
        d.split(self.groups, self.types)
        before = self.menu.read_text()
        self.assertIn("u8 messages[]", before)
        self.assertIn("Menu messages.", before)
        self.table.write_text(self.table.read_text().replace("messages", "titles"))
        self.edit(command="rewrite")
        self.assertEqual(self.menu.read_text(), before.replace("messages[]", "titles[]"))
        d.check(self.groups, self.types)

    def test_one_definition_for_both_releases(self):
        """An object of both has the name of the USA one; a list can be longer in Europe."""
        d.split(self.groups, self.types)
        self.edit(name="count", type="u32", comment="Number of messages.", labels=["D_FE_00000084"])
        here, longer = d.Place("pal", "LEVEL1.REL", 136, 12), d.Place("pal", "FE.REL", 140, 4)
        new = d.Place("pal", "FE.REL", 144, 4)
        self.groups["D_L01_00000080"].append(here)
        self.groups["D_FE_00000084"].append(longer)
        self.groups["D_PAL_FE_00000090"] = [new]
        self.data |= {here: b"long letters"[:11] + b"\0", longer: b"\1\0\0\0", new: struct.pack("<f", 0.5)}
        self.uses["D_PAL_FE_00000090"] = []
        d.split(self.groups, self.types)
        text = (self.home / "src/data/frontend/unnamed.c").read_text()
        # It is zero in one release only, so the values come from the disc.
        self.assertIn('/* Number of messages. */\nu32 count[1] = {\n#include "data_inc/D_FE_00000084.inc"', text)
        self.assertIn('f32 D_PAL_FE_00000090[1] = {\n#include "data_inc/D_PAL_FE_00000090.inc"', text)
        self.assertIn("char D_L01_00000080[]", self.menu.read_text())
        self.data[longer] = b"\1\0\0"
        self.groups["D_FE_00000084"][1] = longer._replace(size=3)
        with self.assertRaisesRegex(ValueError, "does not fit .*pal"):
            d.check(self.groups, self.types)

    def test_manual_edits_survive_split(self):
        d.split(self.groups, self.types)
        self.menu.write_text("/* Headings */\n" + self.menu.read_text().replace("char D_L01_00000080", "s8 headings"))
        d.split(self.groups, self.types)
        self.assertIn("/* Headings */", self.menu.read_text())
        self.assertEqual(d.catalog()["D_L01_00000080"].name, "headings")
        self.assertEqual(d.catalog()["D_L01_00000080"].kind, "s8")
        self.table.write_text(self.table.read_text().replace("headings", "titles"))
        with self.assertRaisesRegex(ValueError, "conflicting"):
            d.split(self.groups, self.types)
        self.assertIn("headings", self.menu.read_text())

    def test_a_join_retires_the_definitions_inside(self):
        rest = self.c._replace(offset=136, size=12)
        self.groups["tail"], self.data[rest], self.uses["tail"] = [rest], struct.pack("<3I", 1, 2, 3), []
        d.split(self.groups, self.types)
        self.edit(labels=["D_FE_00000084"], type="s32", comment="Kept.")
        with self.assertRaisesRegex(ValueError, "missing"):
            whole = self.groups.copy()
            del whole["tail"]
            d.split(whole, self.types)
        del self.groups["tail"]
        whole = self.c._replace(size=16)
        self.groups["D_FE_00000084"], self.data[whole] = [whole], bytes(4) + self.data[rest]
        for area in ("boot", "levels"):
            d.save(self.home / "config" / area / "data_blocks.tsv", "FE.REL\t0x84\t16\tD_FE_00000084\n# interior\t0x88:tail\n")
        tail = self.home / d.catalog()["tail"].source
        self.assertTrue(tail.exists())
        d.split(self.groups, self.types)
        blocks, definitions, _ = d.check(self.groups, self.types)
        self.assertNotIn("tail", blocks)
        self.assertFalse(tail.exists())
        self.assertIn("s32 D_FE_00000084[4]", definitions["D_FE_00000084"])
        self.assertIn("Kept.", (self.home / blocks["D_FE_00000084"].source).read_text())

    def test_no_partial_edits(self):
        d.split(self.groups, self.types)
        before = self.table.read_bytes()
        for change in (dict(name="D_FE_00000084"), dict(name="if"), dict(comment="word 0xFF"),
                       dict(comment="value 35"), dict(comment="*/"), dict(type="Bad"),
                       dict(name="same", labels=["D_L01_00000080", "D_FE_00000084"])):
            with self.assertRaises(ValueError):
                self.edit(**change)
        self.assertEqual(self.table.read_bytes(), before)

    def test_reject_unsupported_source_or_extent(self):
        d.split(self.groups, self.types)
        original = self.menu.read_text()
        for text in (original.replace("[]", "[9]"), original.replace("D_L01_00000080.inc", "D_other.inc"),
                     original * 2, "/* 42 */\n" + original, original + "int x = 3;",
                     original.replace('#include "data_inc/D_L01_00000080.inc"', "0xAB")):
            self.menu.write_text(text)
            with self.assertRaises(ValueError):
                d.check(self.groups, self.types)

    def test_a_symbol_of_the_disc_is_the_name(self):
        symbol = "_Q23Ape12Inst__3Ape.0$s_ape"
        other = self.c._replace(offset=140, size=8)
        zeros = {"G_count$": [self.a._replace(offset=136, size=4), self.b._replace(offset=272)]}
        self.groups.clear()
        self.groups.update({symbol: [self.c, self.a], "_Q23Ape12Inst__3Ape_0$s_ape": [other], **zeros})
        self.uses.update({label: [] for label in self.groups})
        self.data.update({other: b"\1" * 8, self.c: b"\1" * 4, self.a: b"\2" * 4,
                          **{p: bytes(p.size) for p in zeros["G_count$"]}})
        d.split(self.groups, self.types)
        blocks, definitions, found = d.check(self.groups, self.types)
        self.assertEqual(blocks[symbol].name, "_Q23Ape12Inst__3Ape_0$s_ape_data")
        self.assertEqual(blocks["_Q23Ape12Inst__3Ape_0$s_ape"].name, "_Q23Ape12Inst__3Ape_0$s_ape")
        self.assertIn(f'"data_inc/{symbol}.inc"', definitions[symbol])
        self.assertIn("[SIZE_G_count$] = {0}; /* G_count$ */", definitions["G_count$"])
        self.assertEqual(found, {"G_count$"})

    def test_names_that_differ_in_case_have_their_own_include_file(self):
        self.groups.clear()
        self.groups.update({"fieldScale": [self.a], "fieldscale": [self.b], "other": [self.c]})
        self.data[self.c] = b"\1" * 4
        self.uses.update({label: [] for label in self.groups})
        files = d.include_files(self.groups)
        self.assertEqual(files["other"], "other.inc")
        self.assertEqual(len({name.lower() for name in files.values()}), 3)
        d.split(self.groups, self.types)
        _, definitions, _ = d.check(self.groups, self.types)
        for label, name in files.items():
            self.assertIn(f'"data_inc/{name}"', definitions[label])

    def test_subject_of_a_block(self):
        for symbol, subject in (("_12AglShaderMgr$s_pass", "agl_shader_mgr"), ("_vt$13QwarkPostJump", "qwark_post_jump"),
                                ("_Q23Ape12Inst__3Ape.0$s_ape", "ape"), ("g_pClankPlayer", "clank_player"),
                                ("g_plr_speed", "plr"), ("HUD_AmmoCounterData", "hud"),
                                ("ArenaAmoeboid_TypeInit__FP8MobyType", "arena_amoeboid"),
                                ("Update__16QwarkFallToDeathf", "qwark_fall_to_death"),
                                ("D_L01_0021AE00", ""), ("func_L13_049CA0", ""), ("func_0019CCD0", "")):
            self.assertEqual(d.topic_name(d.owner(symbol)), subject, symbol)
        for symbol, subject in (("agxVertexBufferSet__FR9AgxBuffer", "agx"), ("getNodeName__FPCc", ""),
                                ("sceCdInit", "sce"), ("HUD_Update__Fv", "HUD"), ("zcfree", "zcfree")):
            self.assertEqual(d.owner(symbol, True), subject, symbol)

    def test_an_address_gives_no_subject(self):
        for name in ("func_001000", "func_FE_0A1B2C", "func_L08_0A1B2C", "func_PAL_FE_0A1B2C", "func_PAL_L01_0A1B2C",
                     "D_PAL_L01_00200000", "D_PAL_00200000"):
            self.assertEqual(d.owner(name, True), "", name)

    def test_neighbours_give_a_subject(self):
        places = [self.a._replace(offset=128 + 4 * i) for i in range(5)]
        labels = ["Moby_a", "D_L01_00000084", "Moby_b", "D_L01_0000008C", "Hud_c"]
        known = d.topics(dict(zip(labels, [[p] for p in places])), dict.fromkeys(labels, ()))
        self.assertEqual([known[x] for x in labels], ["moby", "moby", "moby", "", "hud"])

    def test_a_string_follows_the_record_that_holds_its_address(self):
        text = self.a._replace(offset=200)
        groups = {"Moby_typeInfo": [self.a], "D_L01_000000C8": [text]}
        data = {self.a: struct.pack("<I", 200), text: b"abc\0"}
        image = struct.pack("<15I", 0, 256, *[0] * 11, 60, 0)
        path = self.home / "baserom/us/BIN/LEVEL1.REL"
        path.parent.mkdir(parents=True)
        path.write_bytes(image)
        site = d.rel.PackedRelocation(3, 128)
        for sites, holders in (([site], {"D_L01_000000C8": {"Moby_typeInfo": 1}}), ([], {}),
                               ([d.rel.PackedRelocation(0, 128)], {})):
            with patch.object(d.rel, "iter_packed_relocations", return_value=sites):
                self.assertEqual(find_pointers(groups, data), (holders, {"Moby_typeInfo"} if holders else set()))
        uses = dict.fromkeys(groups, ())
        self.assertEqual(d.topics(groups, uses, {"D_L01_000000C8": {"Moby_typeInfo": 1}})["D_L01_000000C8"], "moby")
        self.replace("TOPIC_LIMIT", 9)
        self.assertEqual(set(d.topic_files(groups, uses, {"D_L01_000000C8": {"Moby_typeInfo": 1}}).values()),
                         {"src/data/01_museum/moby_types"})

    def test_type_must_fit_all_places(self):
        self.data[self.b] = b"\xff" * 8
        self.assertEqual(d.infer([self.a, self.b], [("v", "", "float")], self.data, self.types), "u32")
        p = self.b._replace(offset=257)
        self.assertEqual(d.infer([p], [("v", "", "int *")], {p: b"\xff" * 8}, self.types), "u8")
        self.assertEqual(d.infer([self.b], [("v", "", "unsigned long")], self.data, self.types), "u64")
        for raw, kind in ((struct.pack("<2f", 1.5, 0), "f32"), (struct.pack("<2I", 7, 0), "u32"), (b"T6,\0abc\0", "char"),
                          (b"%d" + bytes(6), "char"), (b"ABCD" * 2, "u32")):
            self.assertEqual(d.infer([self.b], [], {self.b: raw}, self.types), kind)
        for raw in (b"T6,\0abc\0", struct.pack("<2f", 1.5, 0)):
            self.assertEqual(d.infer([self.b], [], {self.b: raw}, self.types, True), "u32")
        self.assertEqual(self.types["f32"].literal(b"\0\0\0\x80", 0), "-0.0f")
        for bits, text in ((0x7F7FFFFF, "3.40282347e+38f"), (0xFF7FFFFF, "-3.40282347e+38f"), (0x7149F2CA, "1.00000002e+30f"),
                           (0x7F7FFFFE, None), (0x799A130C, None), (0x7F800000, None), (0x7FC00000, None), (0x00000001, None)):
            raw = struct.pack("<I", bits)
            self.assertEqual(self.types["f32"].fits(self.a, raw), text is not None)
            if text:
                self.assertEqual(self.types["f32"].literal(raw, 0), text)
        self.assertEqual(self.types["s32"].literal(b"\0\0\0\x80", 0), "0x80000000")
        self.assertEqual(self.types["s64"].literal(b"\xfe" + b"\xff" * 7, 0), "(s64)0xFFFFFFFFFFFFFFFEUL")

    def test_nested_layout_padding_and_pointers(self):
        d.save(self.home / "include/data/a.h", "typedef struct { Pair pairs[2]; void *next; } Group;")
        d.save(self.home / "include/data/b.h", "typedef struct Pair { u8 tag; short n; } Pair;")
        types, text = d.layouts()
        g = types["Group"]
        self.assertLess(text.index("struct Pair {"), text.index("Pair pairs"))
        self.assertEqual((g.size, g.align), (12, 4))
        self.assertEqual(g.literal(bytes(12), 0), "{{{0, 0}, {0, 0}}, (void *)0x0U}")
        p = self.a._replace(size=12)
        self.assertTrue(g.fits(p, bytes(12)))
        self.assertFalse(g.fits(p, b"\0\1" + bytes(10)))
        self.assertFalse(g.fits(self.b, bytes(8)))

    def test_a_pointer_does_not_wait_for_its_record(self):
        d.save(self.home / "include/data/a.h", "typedef struct { Node *first; const Path *path; } List;")
        d.save(self.home / "include/data/b.h", "typedef struct { List owner; Node *next; } Node;\n"
                                               "typedef struct { f32 length; } Path;")
        types, text = d.layouts()
        self.assertEqual([types[x].size for x in ("List", "Node", "Path")], [8, 12, 4])
        for name in ("List", "Node", "Path"):
            self.assertLess(text.index(f"typedef struct {name} {name};"), text.index("struct List {"))
        self.assertLess(text.index("struct List {"), text.index("struct Node {"))
        for bad in ("typedef struct { Nod *first; } Leaf;", "typedef struct { Leaf inner; } Leaf;",
                    "typedef struct Node { u8 tag; } Leaf;"):
            d.save(self.home / "include/data/c.h", bad)
            with self.assertRaises(ValueError):
                d.layouts()

    def test_tables_reject_overlap_or_duplicate(self):
        for area in ("boot", "levels"):
            d.save(self.home / "config" / area / "data_blocks.tsv", "# title\n")
        path = self.home / "config/levels/data_blocks.tsv"
        first = "LEVEL1.REL\t0x80\t4\tD_one\n"
        d.save(path, first)
        self.assertEqual(d.placements(), {"D_one": [self.a]})
        for other in (first.replace("80", "81"), first.replace("80", "84"), first.replace("one", "two"),
                      first.replace("LEVEL1", "LEVEL6")):
            d.save(path, first + other)
            with self.assertRaises(ValueError):
                d.placements()

    def test_object_requires_exact_size_and_content(self):
        block = d.Block("D_FE_00000084", "u32", "src/data/frontend/unnamed.c", "count")
        definitions = {"D_FE_00000084": d.declaration(block, [self.c], self.types, True, "")}
        with patch.object(d, "read_program", return_value=[(self.c, ".data", bytes(4))]), \
                patch.object(d.subprocess, "run"), patch.object(d, "compiled") as compiled:
            for value in (bytes(3), bytes(4), bytes(5), b"\0\0\1\0"):
                compiled.return_value = {"count": value}
                failed, quiet = set(), io.StringIO()
                with contextlib.redirect_stdout(quiet), contextlib.redirect_stderr(quiet):
                    result = d.verify_program(self.c[:2], {self.c: "D_FE_00000084"}, {"D_FE_00000084": block},
                                              definitions, self.types, "", [["cpp"]], failed)
                self.assertEqual(result[0][-1], 4 if value == bytes(4) else 0)
                self.assertEqual(failed, set() if value == bytes(4) else {"D_FE_00000084"})
            compiled.return_value = {}
            with self.assertRaisesRegex(ValueError, "symbol set"):
                d.verify_program(self.c[:2], {self.c: "D_FE_00000084"}, {"D_FE_00000084": block}, definitions, self.types, "", [["cpp"]])

    def test_compiled_objects(self):
        names = b"\0count\0zero\0"
        symbols = bytes(16) + elf.ELF_SYMBOL.pack(1, 4, 4, 0x11, 0, 1) + elf.ELF_SYMBOL.pack(7, 0, 12, 0x11, 0, 2)
        body = b"\1\2\3\4\5\6\7\x08" + symbols + names

        def image(relocations=0):
            at = 52
            sections = [bytes(40), elf.SECTION_HEADER.pack(0, 1, 3, 0, at, 8, 0, 0, 4, 0),
                        elf.SECTION_HEADER.pack(0, 8, 3, 0, at, 12, 0, 0, 4, 0),
                        elf.SECTION_HEADER.pack(0, 2, 0, 0, at + 8, len(symbols), 4, 1, 4, 16),
                        elf.SECTION_HEADER.pack(0, 3, 0, 0, at + 8 + len(symbols), len(names), 0, 0, 1, 0),
                        elf.SECTION_HEADER.pack(0, 9, 0, 0, at, relocations, 3, 1, 4, 8)]
            head = b"\x7fELF\1\1\1" + bytes(9) + struct.pack(
                "<HHIIIIIHHHHHH", 1, 8, 1, 0, 0, at + len(body), 0, 52, 0, 0, 40, len(sections), 0)
            return head + body + b"".join(sections)

        path = self.home / "a.o"
        path.write_bytes(image())
        self.assertEqual(d.compiled(path), {"count": b"\5\6\7\x08", "zero": bytes(12)})
        path.write_bytes(image(8))
        with self.assertRaisesRegex(ValueError, "relocatable"):
            d.compiled(path)

    def test_an_edit_needs_no_dump_of_the_other_release(self):
        d.save(self.home / "baserom/us/BIN/LEVEL1.REL", "")
        places = {"one": [self.a], "two": [self.a._replace(version="pal")]}
        with patch.object(d, "read_program", lambda version, program, places: [(p, ".data", b"here") for p in places]):
            self.assertEqual(inputs(places, partial=True)[0], {self.a: b"here"})
            self.assertEqual(len(inputs(places)[0]), 2)
        block = d.Block("one", "u32", "src/data/01_museum/various.c", "one")
        groups = {"one": [self.a, self.a._replace(version="pal", size=8)]}
        d.validate({"one": block}, groups, self.types, {self.a: b"here"})
        groups["one"][1] = self.a._replace(version="pal", size=6)
        with self.assertRaisesRegex(ValueError, "does not fit"):
            d.validate({"one": block}, groups, self.types, {self.a: b"here"})

    def test_progress_by_program(self):
        path = self.home / d.PROGRESS
        lines = "us\tboot\t.data\t8\t4\nus\tboot\t.rodata\t2\t1\npal\tboot\t.data\t6\t6\n"
        d.save(path, lines)
        self.assertEqual(d.by_program("us"), {"boot": (10, 5)})
        self.assertEqual(d.by_program("pal"), {"boot": (6, 6)})
        for wrong in (lines + lines, lines.replace("8\t4", "3\t4")):
            d.save(path, wrong)
            with self.assertRaises(ValueError):
                d.progress()

    def test_set_refuses_type_that_only_fits_one_placement(self):
        self.groups["D_L01_00000080"][1] = other = self.b._replace(offset=258)
        self.data[other] = self.data[self.b]
        d.split(self.groups, self.types)
        with self.assertRaisesRegex(ValueError, "does not fit"):
            self.edit(type="u32")

    def test_check_progress_distinguishes_boot_sections(self):
        d.save(self.home / "config/versions/us/programs.tsv", "boot\t.rodata\t80\t4\t1\thash\n")
        groups = {"D_L01_00000080": [self.a._replace(program="SCUS_976.23")]}
        path = self.home / d.PROGRESS
        d.save(path, "us\tSCUS_976.23\t.rodata\t4\t4\n")
        d.check_progress(groups)
        d.save(path, "us\tSCUS_976.23\t.data\t4\t4\n")
        with self.assertRaisesRegex(ValueError, "cover"):
            d.check_progress(groups)

    def test_tools_are_pinned(self):
        tool = self.home / "cpp"
        tool.write_bytes(b"tool")
        pin = d.hashlib.sha256(b"tool").hexdigest()
        profile = {"id": d.PROFILE, "flags": {"cpp": [], "cc1": ["-O2"], "as": []},
                   "toolchain": dict.fromkeys(("cpp_sha256", "cc1_sha256", "as_sha256", "windows_runner_sha256"), pin)}
        d.save(self.home / d.TOOLCHAIN, json.dumps({"profiles": [profile]}))
        args = SimpleNamespace(cpp=tool, cc1=tool, assembler=tool, windows_runner=tool, wsl=None)
        path = str(tool.resolve())
        self.assertEqual(d.compiler(args)[1], [path, path, "-O2", "blocks.i", "-o", "blocks.s"])
        tool.write_bytes(b"other")
        with self.assertRaisesRegex(ValueError, "pin"):
            d.compiler(args)


class DataReportTests(unittest.TestCase):
    def test_data_is_in_the_sums_and_changes_no_code(self):
        programs = {"SCUS_976.23": (8, 4), "LEVEL1.REL": (12, 12), "LEVEL2.REL": (20, 0)}
        for part in ("boot_units", "level_units"):      # a few units are enough here
            patcher = patch.object(report, part, return_value=getattr(report, part)()[:20])
            patcher.start()
            self.addCleanup(patcher.stop)
        with patch.object(report.data_in_c, "by_program", lambda version: programs if version == "us" else {}):
            us = report.generate_report(versions.get("us"))
            pal = report.generate_report(versions.get("pal"))
        with patch.object(report.data_in_c, "by_program", lambda version: {}):
            plain = report.generate_report(versions.get("us"))
        fields = ("total_data", "matched_data", "matched_data_percent")
        sums = {c["id"]: tuple(c["measures"].get(f) for f in fields) for c in us["categories"]}
        self.assertEqual([us["measures"][f] for f in fields], ["40", "16", 40.0])
        self.assertEqual(sums["boot"], ("8", "4", 50.0))
        self.assertEqual(sums["levels"], ("32", "12", 37.5))
        self.assertEqual(sums[LEVEL_NAMES["LEVEL1"][0]], ("12", "12", 100.0))
        self.assertEqual(sums["shared"], (None, None, None))
        self.assertEqual(sums["c_source"], (None, None, None))
        self.assertNotIn("total_data", pal["measures"])
        for item in (us, *us["categories"]):
            for field in fields:
                item["measures"].pop(field, None)
        self.assertEqual(us, plain)

    def test_committed_report_holds_the_measured_data(self):
        for version, path in report.REPORTS.items():
            programs = report.data_in_c.by_program(version)
            measures = json.loads(path.read_text(encoding="utf-8"))["measures"]
            self.assertEqual(int(measures.get("total_data", 0)), sum(n for n, _ in programs.values()))
            self.assertEqual(int(measures.get("matched_data", 0)), sum(n for _, n in programs.values()))
            if programs:
                self.assertEqual(set(programs), {*MODULE_DIRS, versions.get(version).exe})


if __name__ == "__main__":
    unittest.main()
