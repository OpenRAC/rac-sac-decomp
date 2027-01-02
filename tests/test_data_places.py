#!/usr/bin/env python3
"""Tests of the places of the initialised data.  All data is synthetic: no disc, no compiler."""

from __future__ import annotations

import contextlib
import io
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

import data_places as dp  # noqa: E402
import link_module as link  # noqa: E402

BOOT = dp.RELEASES["us"].boot


def module(n, data=bytes(range(1, 13))):
    return dp.Program("us", f"LEVEL{n}.REL", [(".data", 0, len(data))], data)


def label(programs):
    return dp.identify(programs)[0]


class TableTests(unittest.TestCase):
    def test_table_is_an_exact_partition(self):
        bounds = {"one": [(".data", 4, 9), (".rodata", 12, 14)]}
        rows = [dp.HEADER, "one\t0x4\t5\tfirst", "one\t0xc\t2\t_vt$9last"]
        dp.validate(rows, bounds)
        for bad in (rows[:-1], rows + rows[1:], rows[::-1],
                    *([*rows[:-1], "one\t" + r] for r in
                      ("0xb\t3\tlast", "0xd\t1\tlast", "0xc\t0\tlast",
                       "0xc\t3\tlast", "0xc\t2\tfirst", "0xc\t2\t9last"))):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                dp.validate(bad, bounds)

    def test_public_tables_cover_every_program(self):
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(dp.main(["--check"]), 0)
        for version, release in dp.RELEASES.items():
            paths, scopes = zip(*dp.tables(version), strict=True)
            with self.subTest(version=version):
                self.assertEqual([len(scope) for scope in scopes], [1, 31])
                self.assertEqual([name for name, *_ in scopes[0][release.boot]], list(dp.SECTIONS))
                self.assertTrue(all(path.is_relative_to(release.config) for path in paths))


class ProgramTests(unittest.TestCase):
    def retail(self, tail, targets, packed=()):
        """A module with one local pointer at its start, and a tail of zeros."""
        data = struct.pack("<I", targets) + b"abc" + bytes(tail)
        return SimpleNamespace(name="LEVEL1.REL", data=data, packed=dict.fromkeys([0, *packed], 2),
                               word=lambda at: struct.unpack_from("<I", data, at)[0])

    def test_start_of_the_zero_filled_storage(self):
        def measure(retail, sites):
            with patch.object(dp, "local_targets", lambda _retail: sites):
                return dp.bss_start(retail)

        for target in (128, 136, 144):
            self.assertEqual(measure(self.retail(400, target), {0: target}), 128)
        for target, packed in ((120, ()), (160, ()), (144, (200,))):
            with self.subTest(target=target), self.assertRaisesRegex(ValueError, "ambiguous"):
                measure(self.retail(400, target, packed), {0: target})

    def test_declarations(self):
        items = dp.evidence("""
            /* extern int spurious; */
            #define GLOBAL store
            typedef struct { char flag; int n; } Record;
            typedef struct VEC3 { float x, y, z; } VEC3;
            typedef struct { VEC3 *first, *last; unsigned long key[2]; } Table;
            extern Record GLOBAL[2];
            extern const int *a, b[4];
            extern unsigned char alias[] __asm__("raw");
            extern void (*callback)(int);
            extern void (*const handlers[])(void);
            extern struct Foo { float x; } *ptr;
            extern int call(int x, int y);
            extern const VEC3 up;
            extern Table _6Player$table;
        """)
        self.assertEqual(set(items), {"store", "a", "b", "raw", "callback", "handlers", "ptr", "up",
                                      "_6Player$table"})
        self.assertEqual(items["store"], ("Record[2]", 16, True))
        self.assertEqual(items["a"], ("const int *", 4, False))
        self.assertEqual(items["b"], ("const int[4]", 16, True))
        self.assertEqual(items["raw"], ("unsigned char[]", None, True))
        self.assertEqual(items["callback"][1], 4)
        self.assertEqual(items["handlers"][1], None)
        self.assertEqual(items["ptr"][1], 4)
        self.assertEqual(items["up"], ("const VEC3", 12, True))
        self.assertEqual(items["_6Player$table"], ("Table", 24, True))

    def test_extent_requires_agreement(self):
        p = module(1)
        p.declare(0, "a.c", "item", ("int[2]", 8, True))
        p.mark(4)
        p.split()
        self.assertEqual(p.blocks, {0: 8, 8: 12})
        p.declare(0, "b.c", "item", ("int", 4, False))
        p.split()
        self.assertEqual(p.blocks, {0: 4, 4: 12})

    def test_symbol_inside_a_declared_array_starts_a_block(self):
        p = module(1)
        p.declare(0, "a.c", "item", ("int[3]", 12, True))
        p.name("g_second", 4)
        p.mark(8)
        p.split()
        self.assertEqual(p.blocks, {0: 4, 4: 8, 8: 12})

    def test_declared_ends(self):
        for kind, size, aggregate, blocks in (
                ("int", 4, False, {0: 4, 4: 12}),               # a number ends there
                ("float[2]", 8, True, {0: 8, 8: 12}),           # so does a counted array
                ("const VEC2", 8, True, {0: 8, 8: 12}),         # and a vector
                ("Settings", 8, True, {0: 12}),                 # a record may be longer
                ("int[]", None, True, {0: 12})):
            with self.subTest(kind=kind):
                p = module(1)
                p.declare(0, "a.c", "item", (kind, size, aggregate))
                p.split()
                self.assertEqual(p.blocks, blocks)
        p.declare(0, "b.c", "item", ("int", 4, False))          # not certain any more
        p.split()
        self.assertEqual(p.blocks, {0: 12})

    def test_address_of_a_method_table_is_no_size(self):
        p = module(1)
        p.declare(0, "a.c", "_vt$6Player", ("int", 4, False))
        p.split()
        self.assertEqual(p.blocks, {0: 12})

    def test_alignment_stays_with_the_object(self):
        p = module(1, b"\1\0\0\0" + bytes(4) + b"\2\0\0\0" + bytes(20))
        for at in (0, 8):
            p.declare(at, "a.c", f"item{at}", ("int", 4, False))
        p.split()
        self.assertEqual(p.blocks, {0: 8, 8: 12, 12: 32})

    def test_texts(self):
        pool = b"first one\0".ljust(16, b"\0") + b"%d\0".ljust(8, b"\0") + b"another text\0".ljust(16, b"\0")
        data = b"named\0\0\0" + pool + struct.pack("<2f", 1.5, 2.5)
        p = module(1, data)
        p.split()
        # The first text has the start of the section; nothing names the others.
        self.assertEqual(p.blocks, {0: 8, 8: 48, 48: 56})
        p.mark(24)
        p.split()
        self.assertEqual(p.blocks, {0: 8, 8: 24, 24: 32, 32: 48, 48: 56})

    def test_no_text_in_pointers_or_short_numbers(self):
        p = module(1, bytes(range(1, 9)) + b"!#&'" + bytes(4) + bytes(range(1, 9)))
        p.split()
        self.assertEqual(p.blocks, {0: 24})
        p = module(1, bytes(range(1, 9)) + b"abcdefg\0")
        p.split()
        self.assertEqual(p.blocks, {0: 8, 8: 16})
        p.targets[8] = 0
        p.split()
        self.assertEqual(p.blocks, {0: 16})

    def test_short_text_alone_is_a_number(self):
        numbers = struct.pack("<2I", 1, 2)
        p = module(1, numbers + b"abcd\0\0\0\0" + numbers)
        p.split()
        self.assertEqual(p.blocks, {0: 24})
        p = module(1, numbers + b"abcd\0\0\0\0" + b"efgh\0\0\0\0" + numbers)
        p.split()
        self.assertEqual(p.blocks, {0: 8, 8: 24, 24: 32})
        p = module(1, b"abcd\0\0\0\0" + numbers)
        p.split()
        self.assertEqual(p.blocks, {0: 16})
        p.declare(0, "a.c", "item", ("const char[]", None, True))
        p.split()
        self.assertEqual(p.blocks, {0: 8, 8: 16})

    def test_names_inside_records(self):
        rows = [name.ljust(16, b"\0") + struct.pack("<2I", 3, 4) for name in
                (b"first gadget", b"second gadget", b"third")]
        p = module(1, b"".join(rows))
        p.split()
        self.assertEqual(p.blocks, {0: 72})
        p = module(1, rows[0] + bytes(range(1, 9)) + b"".join(rows[1:]))
        p.split()
        self.assertEqual(p.blocks, {0: 16, 16: 32, 32: 48, 48: 80})

    def test_switch_table_has_its_exact_size(self):
        p = module(1, bytes(range(1, 33)))
        p.mark(8)
        p.fixed[8] = 12
        p.mark(12)
        p.split()
        self.assertEqual(p.blocks, {0: 8, 8: 20, 20: 32})

    def test_version_mark_of_a_library_is_an_object(self):
        p = module(1, bytes(range(1, 9)) + b"PsII" + b"libtest 1234" + bytes(4))
        p.declare(0, "a.c", "table", ("int[7]", 28, True))
        p.split()
        self.assertEqual(p.blocks, {0: 8, 8: 28})

    def test_repeated_constants_behind_a_record(self):
        names = b"one\0two\0"
        data = names + b"\1\0\0\0" + bytes(16) + b"\2\0\0\0" + bytes(16) + b"end."
        p = module(1, data)
        for at in (8, 28):
            p.targets.update({at + 4 * i: (0, 4)[i % 2] for i in range(1, 5)})
        p.declare(8, "a.c", "count", ("int", 4, False))
        p.declare(28, "a.c", "other", ("Counter", 4, True))
        p.mark(48)
        p.split()
        self.assertEqual(p.blocks, {0: 8, 8: 12, 12: 28, 28: 32, 32: 48, 48: 52})

    def test_declarations_reach_every_place(self):
        a, b = module(1), module(2, bytes(range(1, 21)))
        a.declare(0, "a.c", "table", ("int[2]", 8, True))
        for p in (a, b):
            p.name("g_table", 0)
            p.mark(4)
        dp.share_votes([a, b])
        for p in (a, b):
            p.split()
        self.assertEqual(a.blocks, {0: 8, 8: 12})
        self.assertEqual(b.blocks, {0: 8, 8: 20})
        self.assertFalse(b.evidence)

    def test_object_with_another_hash_needs_the_code_of_the_program(self):
        code = struct.pack("<4I", 0x3C040000, 0x24840010, 0x03E00008, 0)
        relocs = (link.Reloc(0, link.R_HI16, "item", False), link.Reloc(4, link.R_LO16, "item", False))
        source = link.SourceObject(code, relocs, b"", (), (("f", 0),), (), 0, 8)
        retail = SimpleNamespace(bytes_at=lambda a, b: struct.pack(
            "<4I", 0x3C040012, 0x24843450, 0x03E00008, 0)[a:b])
        self.assertTrue(dp.same_code(retail, 0, source))
        retail.bytes_at = lambda a, b: struct.pack("<4I", 0x3C050012, 0x24843450, 0x03E00008, 0)[a:b]
        self.assertFalse(dp.same_code(retail, 0, source))


class LabelTests(unittest.TestCase):
    def test_first_place_gives_the_label(self):
        boot = dp.Program("us", BOOT, [(".data", 0, 12)], bytes(range(1, 13)))
        programs = [boot, dp.Program("us", "FE.REL", [(".data", 0, 12)], bytes(range(1, 13))),
                    module(10), module(2)]
        for count, expected in ((4, "D_L02_00000000"), (3, "D_L10_00000000"),
                                (2, "D_FE_00000000"), (1, "D_00000000")):
            for p in programs[:count]:
                p.declare(0, "a.c", "object", None)
                p.split()
            self.assertEqual(set(label(programs[:count]).values()), {expected})

    def test_symbol_is_the_label(self):
        a, b = module(1), module(2)
        for p in (a, b):
            p.declare(4, "a.c", "D_L01_00000004", ("int", 4, False))
            p.split()
        b.symbols["g_speed"] = 4
        self.assertEqual(label([a, b])[a.key, 4], "g_speed")
        b.symbols["speedEnd"] = b.symbols["a_speed"] = 4
        self.assertEqual(label([a, b])[a.key, 4], "a_speed")
        b.evidence[4].add(("g_speed", "b.c", "int"))             # the sources use this one
        self.assertEqual(label([a, b])[a.key, 4], "g_speed")

    def test_one_symbol_never_names_two_objects(self):
        a, b = module(1), module(2)
        a.name("g_state", 0)
        b.name("g_state", 0)
        b.name("g_other", 4)
        a.mark(4)
        for p in (a, b):
            p.split()
        labels = label([a, b])
        self.assertEqual(labels[a.key, 0], labels[b.key, 0])
        for p in (a, b):
            names = [labels[p.key, at] for at in p.blocks]
            self.assertEqual(len(names), len(set(names)))

    def test_shared_source_does_not_require_equal_content(self):
        a, b = module(3), module(1, b"another size and content")
        for p in (a, b):
            p.declare(0, "test.c", "object", ("int[]", None, True))
            p.split()
        self.assertEqual(set(label([a, b]).values()), {"D_L01_00000000"})

    def test_ambiguous_identity_unites_nothing(self):
        a, b = module(1), module(2)
        for at in (0, 4):
            a.mark(at, ("name", "item"))
        b.mark(0, ("name", "item"))
        for p in (a, b):
            p.split()
        labels, refused = dp.identify([a, b])
        self.assertEqual(refused["ambiguous"], 1)
        self.assertNotEqual(labels[a.key, 0], labels[b.key, 0])

    def test_different_neighbours_do_not_unite(self):
        a, b = module(1), module(2, b"....abcd....")
        for p in (a, b):
            p.mark(0, ("source", "x", "first"))
            p.mark(4)
            p.mark(8, ("source", "x", "last"))
            p.split()
        labels = label([a, b])
        self.assertNotEqual(labels[a.key, 4], labels[b.key, 4])

    def owned(self, data, *functions):
        """Two modules, equal content between two shared objects, each used by other functions."""
        programs = []
        for n, names in enumerate(functions, 1):
            p = module(n, data)
            for at, source in ((0, "first.c"), (len(data) - 4, "last.c")):
                p.declare(at, source, "object", None)
            for i, name in enumerate(names):
                p.symbols[name] = 1000 + i
                p.code[1000 + i] = 4, f"{name}_L{n:02d}.c"
                p.declare(4, f"{name}_L{n:02d}.c", f"D_L{n:02d}_00000004", None)
            p.mark(4)
            p.split()
            programs.append(p)
        return programs

    def test_symbol_never_goes_by_content_to_a_module_without_it(self):
        for symbols, same in ((("g_water", "g_water"), True), (("g_water", None), False),
                              (("g_water", "g_smoke"), False), ((None, None), True)):
            a, b = self.owned(bytes(range(1, 17)), (), ())
            for p, symbol in zip((a, b), symbols, strict=True):
                if symbol:
                    p.name(symbol, 4)
                p.split()
            labels = label([a, b])
            with self.subTest(symbols=symbols):
                self.assertEqual(labels[a.key, 4] == labels[b.key, 4], same)
                self.assertEqual(labels[a.key, 0], labels[b.key, 0])

    def test_equal_content_of_other_owners_is_another_object(self):
        numbers = bytes(range(1, 17))
        for functions, same in (((("Tank", "Draw"), ("Draw",)), True),
                                ((("Tank",), ("Robot",)), False), ((("Tank",), ()), True)):
            a, b = self.owned(numbers, *functions)
            labels = label([a, b])
            with self.subTest(functions=functions):
                self.assertEqual(labels[a.key, 4] == labels[b.key, 4], same)
        a, b = self.owned(b"1234a text\0\0" + b"1234", ("Tank",), ("Robot",))
        labels = label([a, b])
        self.assertEqual(labels[a.key, 4], labels[b.key, 4])

    def test_owner_through_a_pointer(self):
        """The settings of two classes point to equal numbers; the table of a level owns nothing."""
        for holders, same in ((("Tank_settings", "Robot_settings"), False),
                              (("Tank_settings", "Tank_settings"), True),
                              (("LEVEL01_s_mobyTable", "LEVEL02_s_mobyTable"), True)):
            a, b = self.owned(bytes(range(1, 21)), (), ())
            for p, symbol in zip((a, b), holders, strict=True):
                p.name(symbol, 12)
                p.targets[12] = 4
                p.split()
            _symbols, owners = dp.traits([a, b])
            with self.subTest(holders=holders):
                self.assertEqual(owners.get((a.key, 4)) == owners.get((b.key, 4)), same)
                self.assertEqual(bool(owners), "mobyTable" not in holders[0])

    def test_conflict_is_not_transitive(self):
        groups = dp.Groups()
        groups.join(("one", 1), ("two", 2), "source")
        groups.join(("two", 2), ("one", 4), "name")
        self.assertEqual(groups.conflicts["name"], 1)
        self.assertNotEqual(groups.find(("one", 1)), groups.find(("one", 4)))

    def test_equal_neighbours_need_both_anchors(self):
        a, b, c = module(1), module(2), module(3)
        for p in (a, b, c):
            p.mark(0, ("source", "f", "first"))
            p.mark(4)
            p.mark(8, ("source", "f", "other" if p is c else "last"))
            p.split()
        labels = label([b, c, a])
        self.assertEqual(labels[b.key, 4], "D_L01_00000004")
        self.assertNotEqual(labels[b.key, 4], labels[c.key, 4])


class ReleaseTests(unittest.TestCase):
    """A later release follows the first one.  `first` and `last` stand in both."""
    def pair(self, ours, theirs, name="LEVEL1.REL"):
        """The same program of both releases, from lists of blocks (None: nothing starts there)."""
        programs = []
        for version, blocks in (("us", ours), ("pal", theirs)):
            data = b"".join(data for _name, data in blocks)
            p = dp.Program(version, name, [(".data", 0, len(data))], data)
            at = 0
            for item, block in blocks:
                if item:
                    p.declare(at, "a.c", item, None)
                elif item == "":
                    p.mark(at)
                at += len(block)
            programs.append(p)
        return programs

    def names(self, programs):
        """[(label, size)] of each program, in the order of the addresses."""
        labels, _refused = dp.label_blocks(programs)
        return [[(labels[p.key, a], b - a) for a, b in p.blocks.items()] for p in programs]

    def test_blocks_at_one_distance_are_the_same_whatever_their_values(self):
        usa, europe = self.pair([("first", b"head"), ("", b"1234"), ("", b"5678"), ("last", b"tail")],
                                [("first", b"head"), (None, b"abcd"), (None, b"efgh"), ("last", b"tail")])
        ours, theirs = self.names([usa, europe])
        self.assertEqual(theirs, ours)
        self.assertEqual(ours[1], ("D_L01_00000004", 4))

    def test_new_object_has_a_label_of_its_own_release(self):
        ours = [("first", b"head"), ("", b"1234"), ("last", b"tail"), ("", b"rest")]
        new = [("first", b"head"), ("new", b"NEW!"), ("", b"1234"), ("last", b"tail"), ("", b"REST")]
        alone = self.names(self.pair(ours, new)[:1])[0]
        usa, europe = self.names(self.pair(ours, new))
        self.assertEqual(usa, alone)
        self.assertEqual(europe, [alone[0], ("D_PAL_L01_00000004", 4), *alone[1:]])

    def test_longer_and_shorter_object_keep_the_label(self):
        usa, europe = self.names(self.pair(
            [("first", b"head"), ("list", b"1234"), ("", b"text one"), ("", b"text"), ("last", b"tail")],
            [("first", b"head"), ("list", b"12345678"), ("", b"text one"), ("", b"more"), ("last", b"tail")]))
        self.assertEqual([label for label, _size in europe], [label for label, _size in usa])
        self.assertEqual([size for _label, size in europe], [4, 8, 8, 4, 4])

    def test_borders_beside_a_longer_object_follow_the_first_release(self):
        """Nothing in Europe marks the blocks on the two sides of the list that grew."""
        rows = [("first", b"head"), ("", b"1234"), ("", b"list"), ("", b"text"), ("", bytes(4)), ("last", b"tail")]
        other = [(name if name else None, data) for name, data in rows]
        other[2] = "", b"a list.."
        usa, europe = self.names(self.pair(rows, other))
        self.assertEqual([label for label, _size in europe], [label for label, _size in usa])
        self.assertEqual([size for _label, size in europe], [4, 4, 8, 4, 4, 4])

    def test_zeros_do_not_fix_a_place(self):
        """The alignment at the end is shorter; the zeros do not go with the end of the section."""
        rows = [("first", b"head"), ("", b"\1\2\3\4")]
        usa, europe = self.names(self.pair([*rows, ("", bytes(32))], [*rows, ("", bytes(20))]))
        self.assertEqual(europe[:2], usa[:2])
        self.assertEqual(europe[2], (usa[2][0], 20))
        usa, europe = self.names(self.pair([*rows, ("", bytes(16))], [*rows, ("", bytes(48))]))
        self.assertEqual(europe[2], (usa[2][0], 48))

    def test_pairs_need_the_same_number_on_both_sides(self):
        """Blocks of one size with other values: which of them is new cannot be told."""
        def key(text, *sites):
            return text, tuple((site, ("data",)) for site in sites)

        a, b, c, d = key(b"aaaa"), key(b"bbbb"), key(b"cccc"), key(b"dddd")
        self.assertEqual(dp.same_blocks([a, b], [c, d]), [(0, 0), (1, 1)])
        self.assertEqual(dp.same_blocks([a, b], [c, d, a]), [(0, 2)])
        self.assertEqual(dp.same_blocks([a, b], [a, c, d]), [(0, 0)])
        self.assertEqual(dp.same_blocks([a, b], [a, c]), [(0, 0), (1, 1)])
        self.assertEqual(dp.same_blocks([a, b, c], [a, key(b"bbbbbbbb"), c]), [(0, 0), (1, 1), (2, 2)])
        self.assertEqual(dp.same_blocks([key(b"aaaa", 0), b], [c, d, key(b"dddd", 0)]), [(0, 2)])
        self.assertEqual(dp.same_blocks([key(b"aaaa", 0), b], [c, key(b"dddd", 0)]), [])

    def test_one_label_in_every_module_of_the_later_release(self):
        rows = [("first", b"head"), ("", b"1234"), ("last", b"tail")]
        new = [("first", b"head"), ("", b"NEW!"), ("", b"1234"), ("last", b"tail")]
        one, two = self.pair(rows, new), self.pair(rows, new, "LEVEL2.REL")
        labels, _refused = dp.label_blocks([one[0], two[0], one[1], two[1]])
        self.assertEqual({labels[p.key, 4] for p in (one[1], two[1])}, {"D_PAL_L01_00000004"})
        self.assertEqual({labels[p.key, 8] for p in (one[1], two[1])}, {"D_L01_00000004"})

    def test_labels_of_the_first_release_never_unite(self):
        groups = dp.Groups()
        groups.known = {("one", 0): "a", ("two", 0): "b"}
        groups.join(("one", 0), ("three", 0), "source")
        groups.join(("three", 0), ("two", 0), "symbol")
        self.assertEqual(groups.conflicts["other object"], 1)
        self.assertEqual(groups.known[groups.find(("three", 0))], "a")
        groups.join(("four", 0), ("two", 0), "source")
        self.assertEqual(groups.known[groups.find(("four", 0))], "b")

    def test_variant_identifies_data_like_the_usa_source(self):
        with tempfile.TemporaryDirectory() as directory:
            home = Path(directory)
            (home / "src/levels/shared").mkdir(parents=True)
            (home / "src/levels/shared/Draw.c").touch()
            self.enterContext(patch.object(dp, "ROOT", home))
            dp.usa_source.cache_clear()
            self.addCleanup(dp.usa_source.cache_clear)
            self.assertEqual(dp.usa_source("src/pal/levels/shared/Draw.c"), "src/levels/shared/Draw.c")
            for source in ("src/levels/shared/Draw.c", "src/pal/levels/shared/Choose.c", "Draw.c"):
                self.assertEqual(dp.usa_source(source), source)
            p = module(1)
            p.declare(4, "src/pal/levels/shared/Draw.c", "speed", ("float", 4, False))
            self.assertEqual(p.links["source", "src/levels/shared/Draw.c", "speed"], {4})
            self.assertEqual(p.evidence[4], {("speed", "src/pal/levels/shared/Draw.c", "float")})

    def test_object_of_a_row(self):
        """A row can name its directory, and without a recorded hash the code is compared."""
        code = bytes(8)
        seen = []

        def checked(path, _size, pin):
            seen.append((Path(path).as_posix(), pin))
            return link.SourceObject(code, (), b"", (), (("f", 0),), (), 0, 4), pin == "hash"

        retail = link.Retail("LEVEL1.REL", bytes(4) + b"\1" + bytes(27), 0, (0, 32), b"", 0)
        rows = [{"source": "src/a.c", "offset": "8", "size": "8", "objects": ""},
                {"source": "src/pal/b.c", "offset": "16", "size": "8", "objects": "own"},
                {"source": "src/c.c", "offset": "0", "size": "8", "objects": ""}]
        with patch.object(dp, "checked_object", checked):
            _plan, used, missing = dp.link_plan(retail, rows, Path("usa"), {"src/a.c": "hash"})
        self.assertEqual(seen, [("usa/c.o", None), ("usa/a.o", "hash"), ("own/b.o", None)])
        self.assertEqual([row["source"] for row in used], ["src/a.c", "src/pal/b.c"])
        self.assertEqual(missing, ["src/c.c"])

    def test_european_tables_need_the_objects_of_that_release(self):
        with contextlib.redirect_stderr(io.StringIO()) as message, self.assertRaises(SystemExit):
            dp.main(["--objects", "usa"])
        self.assertIn("--own-objects", message.getvalue())
        for arguments, releases in ((["--version", "us"], ["us"]), (["--own-objects", "own"], ["us", "pal"])):
            with patch.object(dp, "generate") as generate:
                dp.main(["--objects", "usa", *arguments])
            self.assertEqual(generate.call_args.args[0], releases)


class JoinTests(unittest.TestCase):
    @staticmethod
    def run_quietly(*arguments):
        with contextlib.redirect_stdout(io.StringIO()):
            dp.main(list(arguments))

    def setUp(self):
        self.scope = {"one": [(".data", 0, 9)], "two": [(".data", 8, 12)]}
        self.rows = [dp.HEADER, "one\t0x00000000\t2\ta", "one\t0x00000002\t3\tb",
                     "one\t0x00000005\t4\tc", "two\t0x00000008\t4\ta"]

    def apply(self, joins, rows=None):
        inputs = {"table": (self.rows if rows is None else rows, self.scope)}
        return dp.join_tables(inputs, joins)["table"].splitlines()

    def test_replay_chain_and_remove_without_objects(self):
        joins = dp.read_joins([dp.JOIN_HEADER, "b\tc\tindexed field", "a\tb\tarray stride"])
        result = self.apply(joins)
        self.assertEqual(result, [dp.HEADER, "one\t0x00000000\t9\ta",
                                  "# interior\t0x00000002:b\t0x00000005:c", self.rows[-1]])
        self.assertEqual(self.apply(joins, result), result)
        self.assertEqual(self.apply(set(), result), self.rows)
        with self.assertRaisesRegex(ValueError, "not adjacent"):
            self.apply({("a", "c")}, result)
        result[2] = "# interior\t0x00000009:b"
        with self.assertRaisesRegex(ValueError, "invalid interior"):
            self.apply(joins, result)

    def test_alternative_successors_and_conflicting_program(self):
        other = [dp.HEADER, "pal\t0x0\t1\ta", "pal\t0x1\t1\td", "pal\t0x2\t1\tb"]
        inputs = {"us": (self.rows, self.scope),
                  "pal": (other, {"pal": [(".data", 0, 3)]})}
        with self.assertRaisesRegex(ValueError, "pal: a and b are not adjacent"):
            dp.join_tables(inputs, {("a", "b")})
        other[-1] = "pal\t0x2\t1\te"
        outputs = dp.join_tables(inputs, {("a", "b"), ("a", "d")})
        self.assertIn("pal\t0x00000000\t2\ta", outputs["pal"])
        self.assertIn("one\t0x00000000\t5\ta", outputs["us"])
        with self.assertRaisesRegex(ValueError, "no program"):
            dp.join_tables(inputs, {("b", "d")})

    def test_separate_sections_and_invalid_rules(self):
        self.scope["one"] = [(".data", 0, 2), (".rodata", 2, 9)]
        with self.assertRaisesRegex(ValueError, "not adjacent"):
            self.apply({("a", "b")})
        for row in ("a\tb", "a\tb\t", "a\tb\tstride 4", "a\tb\tword", "a\ta\tself", "a\t?\tword"):
            with self.subTest(row=row), self.assertRaises(ValueError):
                dp.read_joins([dp.JOIN_HEADER, "a\tb\tword", row])

    def test_cut_before_join_and_replay(self):
        cuts = dp.read_cuts([dp.CUT_HEADER, "-\tb\t2\ttail\trecord end",
                             "tail\tc\t0\tother\tdistinct continuation"])
        inputs = {"table": (self.rows, self.scope)}
        result = dp.join_tables(inputs, {("a", "b")}, cuts)["table"].splitlines()
        self.assertIn("one\t0x00000000\t4\ta", result)
        self.assertIn("one\t0x00000004\t1\ttail", result)
        self.assertIn("one\t0x00000005\t4\tother", result)
        replay = {"table": (result, self.scope)}
        self.assertEqual(dp.join_tables(replay, {("a", "b")}, cuts)["table"].splitlines(), result)
        for row in ("-\tb\t4\td", "-\tb\t2\tc", "-\tf\t2\td"):
            with self.subTest(row=row), self.assertRaises(ValueError):
                dp.join_tables(inputs, set(), dp.read_cuts([dp.CUT_HEADER, row + "\trecord end"]))
        with self.assertRaisesRegex(ValueError, "duplicate fragment"):
            dp.join_tables(replay, set(), {("-", "b", 0): (1, "tail")})
        with self.assertRaisesRegex(ValueError, "unused cut"):
            dp.join_tables(replay, set(), {("-", "b", 0): (2, "incorrect")})

    def test_invalid_cuts(self):
        for row in ("-\ta\t0\tb", "a\tb\t1\tc", "-\ta\t1\ta", "-\ta\t-1\tb", "-\ta", "-\ta\t4/4\tb",
                    "-\ta\t4/2\tb", "-\ta\t4/\tb", "a\tb\t0/4\tc"):
            with self.subTest(row=row), self.assertRaises(ValueError):
                dp.read_cuts([dp.CUT_HEADER, row + "\trecord end"])

    def test_cut_of_one_size_and_cut_of_a_piece(self):
        """One object, and behind it other constants in each program."""
        cuts = dp.read_cuts([dp.CUT_HEADER, "-\ta\t2/9\tfirst\tother constants",
                             "-\ta\t2/4\tsecond\tother constants", "-\tfirst\t3\tlast\tend"])
        rows = [dp.HEADER, "one\t0x00000000\t9\ta", "two\t0x00000008\t4\ta"]
        inputs = {"table": (rows, self.scope)}
        result = dp.join_tables(inputs, set(), cuts)["table"].splitlines()
        self.assertEqual(result, [dp.HEADER, "one\t0x00000000\t2\ta", "one\t0x00000002\t3\tfirst",
                                  "one\t0x00000005\t4\tlast", "two\t0x00000008\t2\ta",
                                  "two\t0x0000000A\t2\tsecond"])
        replay = {"table": (result, self.scope)}
        self.assertEqual(dp.join_tables(replay, set(), cuts)["table"].splitlines(), result)

    def test_block_that_ends_at_the_cut_has_nothing_to_cut(self):
        cuts = dp.read_cuts([dp.CUT_HEADER, "-\ta\t4\ttail\tother object"])
        rows = [dp.HEADER, "one\t0x00000000\t9\ta", "two\t0x00000008\t4\ta"]
        result = dp.join_tables({"table": (rows, self.scope)}, set(), cuts)["table"].splitlines()
        self.assertEqual(result[1:3], ["one\t0x00000000\t4\ta", "one\t0x00000004\t5\ttail"])
        self.assertEqual(result[3], rows[2])

    def test_context_only_changes_the_selected_occurrence(self):
        rows = self.rows[:-1] + ["two\t0x00000008\t2\tx", "two\t0x0000000A\t2\tb"]
        inputs = {"table": (rows, self.scope)}
        cuts = dp.read_cuts([dp.CUT_HEADER, "a\tb\t0\td\tmenu continuation"])
        result = dp.join_tables(inputs, {("a", "d")}, cuts)["table"].splitlines()
        self.assertIn("one\t0x00000000\t5\ta", result)
        self.assertEqual(result[-1], rows[-1])
        with self.assertRaisesRegex(ValueError, "unused cut"):
            dp.join_tables(inputs, set(), {("b", "x", 0): (0, "d")})
        with self.assertRaisesRegex(ValueError, "ambiguous"):
            dp.join_tables(inputs, set(), {("a", "b", 0): (0, "d"), ("a", "c", 0): (0, "d")})

    def test_check_detects_stale_joins_without_private_inputs(self):
        with tempfile.TemporaryDirectory() as directory:
            config = Path(directory)
            table = config / "data_blocks.tsv"
            table.write_text("\n".join(self.rows) + "\n")
            rules = config / "data_joins.tsv"
            (config / "data_cuts.tsv").write_text(dp.CUT_HEADER + "\n")
            rules.write_text(dp.JOIN_HEADER + "\na\tb\tindexed field\n")
            self.enterContext(patch.object(dp, "CONFIG", config))
            self.enterContext(patch.object(dp, "tables", return_value=[(table, self.scope)]))
            with self.assertRaisesRegex(ValueError, "stale"):
                dp.main(["--check"])
            self.run_quietly("--join")
            joined = table.read_text()
            self.assertIn("one\t0x00000000\t5\ta", joined)
            self.run_quietly("--check")
            rules.write_text(dp.JOIN_HEADER + "\n")
            with self.assertRaisesRegex(ValueError, "stale"):
                dp.main(["--check"])
            self.assertEqual(table.read_text(), joined)


class SharingTests(unittest.TestCase):
    def test_subsequence_repeats(self):
        pairs = dp.subsequence("ABACD", "AABC")
        self.assertEqual(len(pairs), 3)
        self.assertTrue(all("ABACD"[i] == "AABC"[j] for i, j in pairs))
        self.assertTrue(all(i < k and j < l for (i, j), (k, l) in dp.pairwise(pairs)))

    def test_insertion_and_short_gap(self):
        x = module(1, b"headabcdefgh" + bytes(8) + b"tinyijklmnoplast")
        y = module(2, b"headmore" + x.data[4:])
        for p, delta in ((x, 0), (y, 4)):
            p.mark(0, ("source", "first.c", "first"))
            p.mark(4)
            p.starts.update(i + delta for i in (4, 12, 20, 24))
            p.mark(32 + delta, ("source", "last.c", "last"))
            p.split()
        labels = label([x, y])
        for i in (4, 12, 20, 24):
            self.assertEqual(labels[x.key, i], labels[y.key, i+4])
        self.assertNotEqual(labels[x.key, 4], labels[y.key, 4])

    def test_open_edge_needs_a_distinctive_run(self):
        data = b"abcdefghijklmnopextra"
        x = module(3, data)
        y = dp.Program("us", BOOT, [(".rodata", 80, 101)], data, 80)
        for p in (x, y):
            p.starts.update([p.base+8, p.base+16])
            p.split()
        labels = label([y, x])
        self.assertEqual(labels[y.key, 80], "D_L03_00000000")
        self.assertEqual(labels[y.key, 88], labels[x.key, 8])
        self.assertNotEqual(labels[y.key, 96], labels[x.key, 16])

    def test_refine_preserves_fixed_object(self):
        x, y, z = [module(n, b"abcdefghijklmnop") for n in (1, 2, 3)]
        x.mark(4)
        z.fixed[0] = 12
        for p in (x, y, z):
            p.mark(0, ("source", "first.c", "first"))
            p.mark(12, ("source", "last.c", "last"))
            p.split()
        labels = label([x, y, z])
        self.assertEqual(x.blocks, y.blocks)
        self.assertEqual(labels[y.key, 4], labels[x.key, 4])
        self.assertNotIn(4, z.blocks)

    def test_pointer_chain_reaches_fixed_point(self):
        x = module(1, b"11112222xxxx")
        y = module(2, b"33334444yyyy")
        for p in (x, y):
            p.mark(4)
            p.mark(8, ("source", "table.c", "table"))
            p.targets = {8: 4, 4: 0}
            p.split()
        labels = label([x, y])
        self.assertEqual(labels[x.key, 0], labels[y.key, 0])
        self.assertEqual(labels[x.key, 4], labels[y.key, 4])

    def test_split_key_pointer_records_with_insertion(self):
        def table(n, keys):
            data = b"head" + b"".join(bytes([k])*4 + b"...." for k in keys) + b"last"
            p = module(n, data)
            p.mark(0, ("source", "first.c", "first"))
            p.mark(len(data)-4, ("source", "last.c", "last"))
            p.starts.update(range(4, len(data)-4, 4))
            p.targets = {8*i: 0 for i in range(1, len(keys)+1)}
            p.split()
            return p

        x, y = table(1, [1, 2, 3]), table(2, [1, 4, 2, 3])
        labels = label([x, y])
        for offset in (12, 16, 20, 24):
            self.assertEqual(labels[x.key, offset], labels[y.key, offset+8])
        self.assertNotEqual(labels[x.key, 12], labels[y.key, 12])

    def test_unbounded_padding_and_single_constant(self):
        x, y = [module(n, b"abcdefgh" + bytes(12)) for n in (1, 2)]
        for p in (x, y):
            p.mark(8)
            p.mark(16)
            p.split()
        labels = label([x, y])
        self.assertEqual(len(set(labels.values())), 6)

    def test_relocation_conflict_rejects_whole_table(self):
        x, y = module(1, b"."*24), module(2, b"."*24)
        for p in (x, y):
            p.mark(0, ("source", "first.c", "first"))
            p.mark(4)
            p.mark(12, ("source", "last.c", "last"))
            p.starts.update([16, 20])
            p.split()
        x.targets = {4: 16, 8: 16}
        y.targets = {4: 16, 8: 20}
        labels = label([x, y])
        self.assertNotEqual(labels[x.key, 4], labels[y.key, 4])
        self.assertNotEqual(labels[x.key, 16], labels[y.key, 16])

    def test_equal_code_shapes_do_not_override_aliases(self):
        x, y = [dp.Program("us", f"LEVEL{n}.REL", [(".data", 32, 48)], bytes(48))
                for n in (1, 2)]
        for p in (x, y):
            p.code = {4: (8, b"same"), 12: (8, b"same")}
            p.mark(32, ("source", "first.c", "first"))
            p.mark(36)
            p.mark(44, ("source", "last.c", "last"))
            p.split()
        x.targets = {36: 4, 40: 4}
        y.targets = {36: 4, 40: 12}
        labels = label([x, y])
        self.assertNotEqual(labels[x.key, 36], labels[y.key, 36])

    def test_indirect_conflict_rolls_back_outer_table(self):
        x, y = module(1, bytes(28)), module(2, bytes(28))
        for p in (x, y):
            p.mark(0, ("source", "first.c", "first"))
            p.mark(4)
            p.mark(12, ("source", "last.c", "last"))
            p.mark(16)
            p.mark(20, ("source", "shared.c", "shared"))
            p.mark(24)
            p.split()
            p.targets = {4: 16, 8: 4, 16: 20 if p is x else 24}
        labels = label([x, y])
        self.assertNotEqual(labels[x.key, 4], labels[y.key, 4])
        self.assertNotEqual(labels[x.key, 16], labels[y.key, 16])
        y.targets[16] = 20
        labels = label([x, y])
        self.assertEqual(labels[x.key, 4], labels[y.key, 4])
        self.assertEqual(labels[x.key, 16], labels[y.key, 16])

    def test_matching_prefix_with_different_alignment(self):
        x = module(1, bytes(range(1, 9)))
        y = module(2, x.data + bytes(4))
        z = module(3, x.data + b"more")
        for p in (x, y, z):
            p.mark(0, ("source", "first.c", "first"))
            p.split()
        label([x, y, z])
        self.assertEqual(y.blocks, {0: 8, 8: 12})
        self.assertEqual(z.blocks, {0: 12})

    def test_different_sites_or_imports_stay_separate(self):
        x, y = module(1, bytes(16)), module(2, bytes(16))
        for p in (x, y):
            p.mark(0, ("source", "first.c", "first"))
            p.mark(4)
            p.mark(12, ("source", "last.c", "last"))
            p.split()
        x.targets[4], y.targets[8] = 0, 0
        labels = label([x, y])
        self.assertNotEqual(labels[x.key, 4], labels[y.key, 4])
        x.targets.clear()
        y.targets.clear()
        x.imports[4], y.imports[4] = (b"a", 0), (b"b", 0)
        labels = label([x, y])
        self.assertNotEqual(labels[x.key, 4], labels[y.key, 4])


if __name__ == "__main__":
    unittest.main()
