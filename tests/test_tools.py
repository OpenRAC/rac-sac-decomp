#!/usr/bin/env python3
"""Unit tests of the repository tools, on synthetic data only.

No game byte is read here: the tests build the small structures they need and
check the behaviour the tools promise.  Run them with:

    python3 -m unittest discover -s tests -v
"""

from __future__ import annotations

import json
import re
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import disc  # noqa: E402
import function_inventory as inventory  # noqa: E402
import function_units  # noqa: E402
import lot_table  # noqa: E402
import mangle  # noqa: E402
import versions  # noqa: E402
import version_check  # noqa: E402
import gen_progress_report  # noqa: E402
import handwritten_asm  # noqa: E402
from c_source_policy import (FIXED_REGISTERS, INSTRUCTION_HELPERS, SAVE_WIDTHS,  # noqa: E402
                             SYSTEM_BLOCKS, VU0_SEQUENCES, instruction_helpers,  # noqa: E402
                             policy_errors)


class MissingSourcesTest(unittest.TestCase):
    """A placement whose source was removed must not be counted in silence."""

    def test_only_the_absent_source_is_reported(self):
        with tempfile.TemporaryDirectory() as folder:
            (Path(folder) / "kept.c").write_text("int kept;\n", encoding="utf-8")
            problems = function_units.missing_sources(["kept.c", "removed.c"], Path(folder))
        self.assertEqual(len(problems), 1)
        self.assertIn("removed.c", problems[0])


class SwitchLabelsTest(unittest.TestCase):
    """The entries of a jump table are labels, a table of functions is not."""

    TABLE = 0x200
    CODE_END = 0x180

    def labels(self, targets, bound=None, jump=0x00800008, relocated=None, boundaries=(0x80,)):
        words = [0] * 0xA0
        code = [0x2C820000 | (len(targets) if bound is None else bound),  # sltiu v0,a0,N
                0x3C020000, 0x24420000 | self.TABLE,                      # lui/addiu v0,table
                0x8C440000, jump, 0]                                      # lw a0,0(v0); jr a0
        words[0x80 // 4:0x80 // 4 + len(code)] = code
        words[self.TABLE // 4:self.TABLE // 4 + len(targets)] = targets
        data = struct.pack(f"<{len(words)}I", *words)
        sites = range(len(targets)) if relocated is None else relocated
        relocs = {self.TABLE + 4 * index: ("local", 3, "", 0) for index in sites}
        rows = [SimpleNamespace(kind=1, site=0x84, low_site=0x88)]
        with mock.patch.object(inventory, "iter_packed_relocations", return_value=rows):
            return inventory.switch_labels(data, self.CODE_END, relocs, list(boundaries))

    def test_case_labels(self):
        self.assertEqual(self.labels([0xA0, 0xB0, 0xA0]), {0xA0, 0xB0})

    def test_bound_limits_the_table(self):
        self.assertEqual(self.labels([0xA0, 0xB0, 0xC0], bound=2), {0xA0, 0xB0})

    def test_rejected_tables(self):
        self.assertEqual(self.labels([0xA0, 0x120], boundaries=(0x80, 0x100)), set())
        self.assertEqual(self.labels([0xA0, 0xB0], relocated=[0]), set())
        self.assertEqual(self.labels([0xA0, 0xB0], jump=inventory.JR_RA), set())


class TerminalBoundsTest(unittest.TestCase):
    def test_named_nonreturning_call(self):
        data = struct.pack("<4I", 0, 0, 3 << 26, 0)
        exports = {0: "__default_terminate"}
        calls = {8: ("named", 4, "abort", 0)}
        self.assertEqual(inventory.terminal_end(data, 0, 16, exports, calls), 16)
        for relocation in (("named", 4, "free", 0), ("named", 4, "abort", 4)):
            self.assertIsNone(inventory.terminal_end(data, 0, 16, exports, {8: relocation}))
        self.assertIsNone(inventory.terminal_end(data, 0, 16, {}, calls))
        self.assertIsNone(inventory.terminal_end(data, 0, 12, exports, calls))

    def test_tail_jump_requires_relocation_and_only_zero_padding(self):
        exports = {0: "sn_dereg_frame", 64: "__deregister_frame_info"}
        local = {4: ("local", 2, "", 0)}
        data = struct.pack("<4I", 0, (2 << 26) | 16, 1, 0)
        self.assertEqual(inventory.terminal_end(data, 0, 16, exports, local), 12)
        self.assertIsNone(inventory.terminal_end(data, 0, 16, exports, {}))
        self.assertIsNone(inventory.terminal_end(data, 0, 16, {0: exports[0]}, local))
        bad_tail = data[:12] + struct.pack("<I", 1)
        self.assertIsNone(inventory.terminal_end(bad_tail, 0, 16, exports, local))
        bad_slot = data[:8] + struct.pack("<II", inventory.JR_RA, 0)
        self.assertIsNone(inventory.terminal_end(bad_slot, 0, 16, exports, local))

    def test_deregister_requires_both_targets(self):
        data = struct.pack("<8I", 0, 0, (3 << 26) | 16, 0, 0, 0, 2 << 26, 0)
        exports = {0: "__deregister_frame", 64: "__deregister_frame_info"}
        calls = {8: ("local", 2, "", 0), 24: ("named", 4, "free", 0)}
        self.assertEqual(inventory.terminal_end(data, 0, 32, exports, calls), 32)
        exports[64] = "unrelated"
        self.assertIsNone(inventory.terminal_end(data, 0, 32, exports, calls))


class DiscTest(unittest.TestCase):
    def test_hash_image(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "sample.bin"
            path.write_bytes(b"rac-sac" * 1000)
            sha1, sha256 = disc.hash_image(path)
            self.assertEqual(len(sha1), 40)
            self.assertEqual(len(sha256), 64)
            self.assertNotEqual(sha1, sha256)

    def test_entry_parsing(self) -> None:
        # A directory record: length 34, extent 7, size 2048, no flags.
        record = bytearray(34)
        record[0] = 34
        struct.pack_into("<I", record, 2, 7)
        struct.pack_into("<I", record, 10, 2048)
        record[25] = 0
        record[32] = 1
        record[33] = ord("A")
        entry = disc.IsoDisc._entry(bytes(record), 0, "")
        self.assertEqual(entry.name, "A")
        self.assertEqual(entry.extent, 7)
        self.assertEqual(entry.size, 2048)
        self.assertFalse(entry.directory)
        self.assertEqual(entry.end, 7 * 2048 + 2048)

    def test_rejects_a_bad_record(self) -> None:
        with self.assertRaises(ValueError):
            disc.IsoDisc._entry(bytes(40), 0, "")


class MangleTest(unittest.TestCase):
    def test_free_function(self) -> None:
        parts = mangle.demangle("GLOBAL_GetFlagBit__FUiUc")
        self.assertEqual(parts["kind"], "free function")
        # The encoding carries the parameter list, not the return type.
        self.assertEqual([str(a) for a in parts["arguments"]],
                         ["unsigned int", "unsigned char"])

    def test_void_function(self) -> None:
        self.assertEqual(mangle.prototype("FADEOVERLAY_IsAtFinalUpAlpha__Fv"),
                         "? FADEOVERLAY_IsAtFinalUpAlpha(void)")

    def test_member_function(self) -> None:
        parts = mangle.demangle("LevelDataCB__11ApeLevelDefP12TiXmlElement")
        self.assertEqual(parts["kind"], "member function")
        self.assertEqual(parts["class"], "ApeLevelDef")
        self.assertEqual([str(a) for a in parts["arguments"]], ["TiXmlElement *"])

    def test_constructor_and_destructor(self) -> None:
        self.assertEqual(mangle.demangle("__11ApeLevelDef")["kind"], "constructor")
        self.assertEqual(mangle.demangle("_$_11ApeLevelDef")["kind"], "destructor")

    def test_unknown_code_is_reported(self) -> None:
        parts = mangle.demangle("weird__Fzz")
        self.assertEqual(str(parts["returns"]), "?")


class BranchTest(unittest.TestCase):
    def test_jump(self) -> None:
        word = 0x0C000000 | (0x1000 >> 2)
        self.assertEqual(inventory.branch_target(word, 0x80), 0x1000)

    def test_conditional_branch(self) -> None:
        word = 0x10800002 | 0xFFFF  # beq $zero, $zero, -1
        self.assertEqual(inventory.branch_target(word, 0x80), 0x80 + 4 - 4)

    def test_cop1_branch(self) -> None:
        word = 0x45000008  # bc1f with the register field 8
        self.assertTrue(inventory.is_branch_word(word))
        self.assertEqual(inventory.branch_target(word, 0x80), 0x80 + 4 + 32)

    def test_vector_opcode_is_not_a_branch(self) -> None:
        self.assertFalse(inventory.is_branch_word(0x4BE52108))


class PolicyTest(unittest.TestCase):
    """The evidence of the project is the instruction the compiler produced."""

    def test_plain_c_is_accepted(self) -> None:
        source = "int f(int a) { return a + 1; }\n"
        self.assertEqual(policy_errors(source), [])

    def test_inline_assembly_is_refused(self) -> None:
        source = "int f(void) { asm(\"nop\"); return 0; }\n"
        self.assertTrue(policy_errors(source))

    def test_global_assembly_is_refused(self) -> None:
        source = "asm(\".word 0x00000000\");\nint f(void) { return 0; }\n"
        self.assertTrue(policy_errors(source))

    def test_register_variable_is_refused(self) -> None:
        source = "int f(void) { register int a = 0; return a; }\n"
        self.assertTrue(policy_errors(source))

    def test_assembler_directive_is_refused(self) -> None:
        source = "int f(void) { .word 0x00000000\n return 0; }\n"
        self.assertTrue(policy_errors(source))

    def test_assembler_name_label_is_allowed(self) -> None:
        source = 'extern int f(void) __asm__("f_00001000");\nint f(void) { return 0; }\n'
        self.assertEqual(policy_errors(source), [])

    def test_comment_does_not_hide_a_verdict(self) -> None:
        source = "/* asm(\"nop\"); */\nint f(void) { return 0; }\n"
        self.assertEqual(policy_errors(source), [])

    # GCC longlong.h's __mips__ umul_ppmm, as upstream writes it.
    UMUL_PPMM = (
        '#define umul_ppmm(w1, w0, u, v) \\\n'
        '  __asm__ ("multu %2,%3"\t\t\t\t\t\t\\\n'
        '\t   : "=l" ((USItype) (w0)),\t\t\t\t\t\\\n'
        '\t     "=h" ((USItype) (w1))\t\t\t\t\t\\\n'
        '\t   : "d" ((USItype) (u)),\t\t\t\t\t\\\n'
        '\t     "d" ((USItype) (v)))\n'
        '#define UMUL_TIME 10\n')

    def test_upstream_runtime_primitive_is_allowed_in_source_and_expansion(self) -> None:
        expanded = ('UDItype f(USItype u, USItype v) { DIunion w; '
                    '__asm__ ("multu %2,%3" : "=l" ((USItype) (w.s.low)), '
                    '"=h" ((USItype) (w.s.high)) : "d" ((USItype) (u)), '
                    '"d" ((USItype) (v))); return w.ll; }\n')
        self.assertEqual(policy_errors(self.UMUL_PPMM), [])
        self.assertEqual(policy_errors(expanded), [])

    def test_rejects_every_other_form_of_the_runtime_primitive(self) -> None:
        operands = ': "=l" (lo), "=h" (hi) : "d" (a), "d" (b)'
        for statement in (
            f'__asm__ __volatile__ ("multu %2,%3" {operands});',
            f'__asm__ ("mult %2,%3" {operands});',
            f'__asm__ ("multu %2,%3\\n\\tnop" {operands});',
            f'__asm__ ("multu %2,%3" {operands} : "memory");',
            '__asm__ ("multu %2,%3" : "=h" (hi), "=l" (lo) : "d" (a), "d" (b));',
            '__asm__ ("multu %2,%3" : "=l" (lo), "=h" (hi) : "d" (a), "r" (b));',
            '__asm__ ("multu %2,%3" : "=l" (lo), "=h" (hi) : "d" (a));',
            '__asm__ ("multu %2,%3" : "=l" (lo), "=h" (hi) : "d" (a), "d" ("b"));',
            '__asm__ ("multu %2,%3" : "=l" (lo), "=h" (hi) : '
            '"d" (({ __asm__ ("nop"); a; })), "d" (b));',
        ):
            with self.subTest(statement=statement):
                self.assertTrue(policy_errors(f'void f(void) {{ {statement} }}'))
        # The primitive does not excuse other assembly beside it.
        self.assertTrue(policy_errors(
            f'void f(void) {{ __asm__ ("multu %2,%3" {operands}); __asm__ ("nop"); }}'))
        self.assertTrue(policy_errors(self.UMUL_PPMM.replace('"multu', '"nop\\n\\tmultu')))

    HELPERS = {
        "EeAbs": '__asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));',
        "EeSqrt": '__asm__ __volatile__("nop\\n\\tnop\\n\\tsqrt.s %0,%1" : "=f"(r) : "f"(x));',
        "EeRsqrt": ('__asm__ __volatile__("nop\\n\\tnop\\n\\trsqrt.s %0,%1,%2" '
                    ': "=f"(r) : "f"(n), "f"(x));'),
        "EeDot3": ('__asm__("mula.s %1,%4\\n\\tmadda.s %2,%5\\n\\tmadd.s %0,%3,%6" : "=f"(r) '
                   ': "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));'),
        "EeSync": '__asm__ __volatile__("sync");',
        "EeSyncP": '__asm__ __volatile__("sync.p");',
        "EeEnableInterrupts": '__asm__ __volatile__("ei");',
        "EeDisableInterrupts": '__asm__ __volatile__("di");',
        "EeCount": '__asm__ __volatile__("mfc0 %0,$9" : "=r"(r));',
        "EeStatus": '__asm__ __volatile__("mfc0 %0,$12" : "=r"(r));',
        "EeSyscall": '__asm__ __volatile__("li $3,%0\\n\\tsyscall" : : "i"(n));',
        "EeCache": '__asm__ __volatile__("cache %0,%1(%2)" : : "i"(n), "i"(n), "r"(n));',
        "EeTagLo": '__asm__ __volatile__("mfc0 %0,$28" : "=r"(r));',
        "EeVectorStatus": '__asm__ __volatile__("cfc2.ni %0,$vi29" : "=r"(r));',
        "EeStoreGp": '__asm__ __volatile__("sw $28,%0" : "=m"(*p));',
        "EeStoreGpClobber": '__asm__ __volatile__("sw $28,%0" : "=m"(*p) : : "memory");',
        "EeGetGp": '__asm__ __volatile__("move %0,$28" : "=r"(r));',
        "EeSetGp": '__asm__ __volatile__("move $28,%0" : : "r"(p) : "memory");',
        "EeSwapGp": '__asm__ __volatile__("move %0,$28\\n\\tmove $28,%1" '
                    ': "=&r"(r) : "r"(p) : "memory");',
        "EeSwapInGp": '__asm__ __volatile__("move %0,$28\\n\\tlw $28,%1" : "=&r"(r) : "m"(*p));',
        "EeSyscallResult": '__asm__ __volatile__("li $3,%1\\n\\tsyscall\\n\\tmove %0,$2" '
                           ': "=r"(r) : "i"(n) : "$2", "$3");',
        "EeDisableInterruptsStatus": '__asm__ __volatile__("di\\n\\tsync.p\\n\\tmfc0 %0,$12" '
                                     ': "=r"(r));',
        "EeSetStatus": '__asm__ __volatile__("mtc0 %0,$12" : : "r"(s));',
        "EeSetErrorEpcToReturn": '__asm__ __volatile__("mtc0 $31,$30");',
        "EeExceptionReturn": '__asm__ __volatile__(".set noreorder\\n\\teret\\n\\t.set reorder");',
        "EeBreak": '__asm__ __volatile__("break 0,1");',
        "EeTrap": '__asm__ __volatile__("teq $0,$0");',
        "EeLoadGp": '__asm__ __volatile__("lw $28,%0" : : "m"(*p) : "memory");',
        "EeStoreGpAt": '__asm__ __volatile__("sw $28,0(%0)" : : "r"(p) : "memory");',
        "EeLoadGpFrom": ('__asm__ __volatile__(".set noreorder\\n\\tlw $28,0(%0)\\n\\tnop\\n\\t'
                         '.set reorder" : : "r"(p) : "memory");'),
        "EeVectorControl": ('__asm__ __volatile__(".set noreorder\\n\\tcfc2.ni %0,$vi28\\n\\t'
                            '.set reorder" : "=r"(r));'),
        "EeVectorCounter": ('__asm__ __volatile__(".set noreorder\\n\\tcfc2.ni %0,$vi26\\n\\t'
                            '.set reorder" : "=r"(r));'),
        "EeSetVectorControl": '__asm__ __volatile__("ctc2.ni %0,$vi28" : : "r"(v));',
        "EeSetVectorStart": '__asm__ __volatile__("ctc2.ni %0,$vi27" : : "r"(v));',
        "EeVectorStart": '__asm__ __volatile__("vcallmsr $vi27");',
        "EePlzcw": '__asm__("plzcw %0,%1" : "=r"(r) : "r"(a));',
        "EeVuTestSphere": ('__asm__ __volatile__(".set noreorder\\n\\tlqc2 $vf1,0(%1)\\n\\t'
                           'vcallms aglPs2VU0Render_TestSphere\\n\\tcfc2.i %0,$vi1\\n\\t'
                           '.set reorder" : "=r"(r) : "r"(sphere));'),
        "EePextlw": '__asm__("pextlw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));',
        "EePpach": '__asm__("ppach %0,$0,%1" : "=r"(r) : "r"(a));',
        "EeCycles": ('__asm__ __volatile__(".set noreorder\\n\\tmfc0 %0,$9\\n\\t.set '
            'reorder" : "=r"(x));'),
        "EeVuStatus": ('__asm__ __volatile__(".set noreorder\\n\\tcfc2.ni '
            '%0,$vi29\\n\\t.set reorder" : "=r"(x));'),
        "EeVuAdd": ('__asm__("vadd.xyzw %0,%1,%2" : "=j"(x) : "j"(x), "j"(x));'),
        "EeVuSub": ('__asm__("vsub.xyzw %0,%1,%2" : "=j"(x) : "j"(x), "j"(x));'),
        "EeVuMul": ('__asm__("vmul.xyzw %0,%1,%2" : "=j"(x) : "j"(x), "j"(x));'),
        "EeVuMax": ('__asm__("vmax.xyzw %0,%1,%2" : "=j"(x) : "j"(x), "j"(x));'),
        "EeVuMin": ('__asm__("vmini.xyzw %0,%1,%2" : "=j"(x) : "j"(x), "j"(x));'),
        "EeVuMaxZero": ('__asm__("vmaxx.xyzw %0,%1,$vf0x" : "=j"(x) : "j"(x));'),
        "EeVuMinOne": ('__asm__("vminiw.xyzw %0,%1,$vf0w" : "=j"(x) : "j"(x));'),
        "EeVuNeg": ('__asm__("vsub.xyzw %0,$vf0,%1" : "=j"(x) : "j"(x));'),
        "EeVuMulX": ('__asm__("vmulx.xyzw %0,%1,%2x" : "=j"(x) : "j"(x), "j"(x));'),
        "EeVuAddX": ('__asm__("vaddx.xyzw %0,%1,%2x" : "=j"(x) : "j"(x), "j"(x));'),
        "EeVuSubX": ('__asm__("vsubx.xyzw %0,%1,%2x" : "=j"(x) : "j"(x), "j"(x));'),
        "EeVuFloatBits": ('__asm__("mfc1 %0,%1" : "=d"(x) : "f"(x));'),
        "EeVuFromBits": ('__asm__("qmtc2.ni %1,%0" : "=j"(x) : "d"(x));'),
        "EeVuMAddX": ('__asm__("vadda.xyzw ACC,$vf0,%1\\n\\tvmaddx.xyzw %0,%2,%3x" : '
            '"=j"(x) : "j"(x), "j"(x), "j"(x));'),
        "EeVuRotate": ('__asm__("vmulax.xyz ACC,%2,%1x\\n\\tvmadday.xyz '
            'ACC,%3,%1y\\n\\tvmaddz.xyz %0,%4,%1z" : "=j"(x) : "j"(x), "j"(x), '
            '"j"(x), "j"(x));'),
        "EeVuTransform": ('__asm__("vmulaw.xyz ACC,%5,$vf0w\\n\\tvmaddax.xyz '
            'ACC,%2,%1x\\n\\tvmadday.xyz ACC,%3,%1y\\n\\tvmaddz.xyz %0,%4,%1z" : '
            '"=j"(x) : "j"(x), "j"(x), "j"(x), "j"(x), "j"(x));'),
        "EePcpyld": '__asm__("pcpyld %0,%1,%2" : "=r"(x) : "r"(x), "r"(x));',
        "EeSetWired": '__asm__ __volatile__("mtc0 %z0,$6" : : "rJ"(x));',
        "EeVuCross": ('__asm__("vsub.w %0,$vf0,$vf0\\n\\tvopmula.xyz '
            'ACC,%1,%2\\n\\tvopmsub.xyz %0,%2,%1" : "=j"(x) : "j"(x), "j"(x));'),
        "EeVuLerp": ('__asm__ __volatile__("mfc1 $8,%2\\n\\tqmtc2.ni '
            '$8,$vf8\\n\\tvadda.xyz ACC,%0,$vf0\\n\\tvmsubax.xyz '
            'ACC,%0,$vf8x\\n\\tvmaddx.xyz %0,%1,$vf8x" : "=j"(x) : "j"(x), '
            '"f"(x), "0"(x) : "$8", "$vf8");'),
    }

    def test_instruction_helpers_are_allowed_and_named(self) -> None:
        self.assertEqual(set(self.HELPERS), set(INSTRUCTION_HELPERS) - set(VU0_SEQUENCES))
        for name, statement in self.HELPERS.items():
            with self.subTest(name=name):
                source = f"float f(float x) {{ float r; {statement} return r; }}"
                self.assertEqual(policy_errors(source), [])
                self.assertEqual(instruction_helpers(source), {name})
        self.assertEqual(instruction_helpers('int f(void) __asm__("g");\n/* asm */\n'), set())
        self.assertEqual(instruction_helpers(self.UMUL_PPMM), set())

    def test_vector_unit_sequences_hold_only_instructions_of_the_unit(self) -> None:
        for name, (text, _, _, _) in VU0_SEQUENCES.items():
            with self.subTest(name=name):
                lines = text.split("\n")
                if ".set noreorder" in lines:
                    self.assertEqual((lines[0], lines[-1]), (".set noreorder", ".set reorder"))
                    lines = lines[1:-1]
                for at, line in enumerate(lines):
                    move = re.fullmatch(r"mfc1 (\$\d+),%\d", line)
                    if move:    # a float on its way into the unit
                        self.assertTrue(any(re.fullmatch(
                            rf"qmtc2\.ni \{move[1]},\$vf\d+", later) for later in lines[at:]))
                    elif line.startswith("mtc1 "):  # a float on its way out
                        register = re.fullmatch(r"mtc1 (\$\d+),%0", line)[1]
                        self.assertRegex(lines[at - 1], rf"qmfc2\.ni \{register},\$vf\d+\Z")
                    else:
                        self.assertRegex(line, r"(v[a-z0-9]+(\.[xyzw]+)?|lqc2|sqc2|qmtc2\.ni"
                                               r"|qmfc2\.ni|ctc2\.ni|cfc2\.ni)( |\Z)")

    def test_vector_unit_sequences_are_the_ones_of_the_sources(self) -> None:
        found: set[str] = set()
        for folder in ("boot", "levels/shared"):
            for path in (ROOT / "src" / folder).glob("*.c"):
                text = path.read_text(encoding="utf-8")
                if "EeVu0" in text:
                    self.assertEqual(policy_errors(text, path.stem), [], path.name)
                    found |= instruction_helpers(text)
        self.assertEqual(set(VU0_SEQUENCES) - found, set())

    def test_rejects_every_other_form_of_an_instruction_helper(self) -> None:
        absolute = self.HELPERS["EeAbs"]
        for statement in (
            absolute.replace("__volatile__", ""),
            absolute.replace("abs.s", "mov.s"),
            absolute.replace("%1", "$f12"),
            absolute.replace('"f"(x)', '"f"(x) : "memory"'),
            absolute.replace('"=f"', '"=&f"'),
            absolute.replace('%1"', '%1\\n\\tnop"'),
            self.HELPERS["EeSqrt"].replace("nop\\n\\tnop", "nop"),
            self.HELPERS["EeDot3"].replace("__asm__", "__asm__ __volatile__"),
            self.HELPERS["EeSync"].replace('"sync"', '""'),
            self.HELPERS["EeSync"].replace('"sync"', '"sync" : : : "memory"'),
            self.HELPERS["EeSyscall"].replace("$3", "$4"),
            self.HELPERS["EeStatus"].replace("$12", "$14"),
            self.HELPERS["EeSetGp"].replace(' : "memory"', ""),
            self.HELPERS["EeGetGp"].replace(")", ' : : "memory")', 1),
            self.HELPERS["EeSetGp"].replace('"memory"', '"$4"'),
            self.HELPERS["EeSyscallResult"].replace(', "$3"', ""),
            self.HELPERS["EeVuAdd"].replace("xyzw", "xyz"),
            self.HELPERS["EeVuMulX"].replace("%2x", "%2y"),
            self.HELPERS["EeVuFromBits"].replace('"d"', '"r"'),
            self.HELPERS["EeVuLerp"].replace('"$vf8"', '"$vf9"'),
        ):
            with self.subTest(statement=statement):
                self.assertTrue(policy_errors(f"float f(float x) {{ {statement} }}"))
        self.assertTrue(policy_errors(absolute))  # outside a function

    def system_sources(self) -> dict[str, str]:
        units = {unit for units, *_ in SYSTEM_BLOCKS.values() for unit in units}
        paths = [path for folder in ("boot", "levels/shared", "levels/frontend")
                 for path in (ROOT / "src" / folder).glob("*.c")
                 if path.stem in units | set(FIXED_REGISTERS)]
        return {path.stem: path.read_text(encoding="utf-8") for path in paths}

    def test_system_blocks_are_accepted_only_in_their_routines(self) -> None:
        sources = self.system_sources()
        wanted = {unit for units, *_ in SYSTEM_BLOCKS.values() for unit in units}
        self.assertEqual(set(sources), wanted | set(FIXED_REGISTERS))
        page = (ROOT / "docs/system-blocks.md").read_text(encoding="utf-8")
        for unit, text in sources.items():
            with self.subTest(unit=unit):
                self.assertEqual(policy_errors(text, unit), [])
                self.assertTrue(policy_errors(text))
                self.assertTrue(policy_errors(text, "func_00100000"))
                self.assertTrue(instruction_helpers(text))
                self.assertIn(f"`{unit}`", page)
        for name, (units, *_) in SYSTEM_BLOCKS.items():
            for unit in units:
                self.assertIn(name, instruction_helpers(sources[unit]), (name, unit))

    def test_a_bound_variable_stays_refused_in_any_other_text(self) -> None:
        unit, form = next(iter(FIXED_REGISTERS.items()))
        declaration = " ".join(form)
        self.assertEqual(policy_errors(f"int f(void) {{ {declaration} return index; }}", unit), [])
        for text in (declaration.replace("$25", "$16"), declaration.replace("int", "long"),
                     declaration.replace("index", "entry")):
            self.assertTrue(policy_errors(f"int f(void) {{ {text} }}", unit), text)
        self.assertTrue(policy_errors(declaration, unit))  # outside a function

    def test_a_save_width_stays_refused_in_any_other_text(self) -> None:
        unit, form = next(iter(SAVE_WIDTHS.items()))
        text = "int f(int x) __attribute__%s;"
        self.assertEqual(policy_errors(text % form, unit), [])
        self.assertTrue(policy_errors(text % form))
        self.assertTrue(policy_errors(text % form, "func_00100000"))
        for other in (form.replace("$20", "$16"), form.replace("128", "64"),
                      "((aligned(4), " + form[2:]):
            self.assertTrue(policy_errors(text % other, unit), other)


class LotTableTest(unittest.TestCase):
    def test_init_and_check(self) -> None:
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "L01.tsv"
            lot_table.main.__wrapped__ if False else None
            path.write_text("\t".join(lot_table.HEADER) + "\n", encoding="utf-8")
            rows = lot_table.read_table(path)
            self.assertEqual(rows, [])
            path.write_text(
                "\t".join(lot_table.HEADER) + "\n"
                "FE.REL\t0x001000\t64\tfunction_inventory:bounded_candidate\t"
                "call+export\tName\t" + "a" * 64 + "\t31\t31\n",
                encoding="utf-8")
            rows = lot_table.read_table(path)
            self.assertEqual(len(rows), 1)
            self.assertEqual(rows[0]["module"], "FE.REL")

    def test_sha_must_be_hex(self) -> None:
        self.assertIsNone(lot_table.SHA.fullmatch("z" * 64))
        self.assertIsNotNone(lot_table.SHA.fullmatch("a" * 64))


class VersionsTest(unittest.TestCase):
    def test_get_version(self) -> None:
        us = versions.get("us")
        self.assertEqual(us.key, "us")
        self.assertEqual(us.id, "SCUS_976.23")
        self.assertTrue(us.primary)

        pal = versions.get("pal")
        self.assertEqual(pal.key, "pal")
        self.assertEqual(pal.id, "SCES_554.96")
        self.assertFalse(pal.primary)

        # Aliases
        self.assertEqual(versions.get("usa").key, "us")
        self.assertEqual(versions.get("europe").key, "pal")
        self.assertEqual(versions.get("SCES_554.96").key, "pal")

        with self.assertRaises(SystemExit):
            versions.get("nonexistent_version")

    def test_committed_programs(self) -> None:
        us = versions.get("us")
        pal = versions.get("pal")
        us_progs = versions.read_programs(us)
        pal_progs = versions.read_programs(pal)
        self.assertEqual(len(us_progs), 214)
        self.assertEqual(len(pal_progs), 214)
        self.assertEqual(us_progs[0][0], "boot")
        self.assertEqual(pal_progs[0][0], "boot")

    def test_read_disc_falls_back_to_the_dump(self) -> None:
        import dataclasses
        import hashlib
        boot = b"\x7fELF synthetic boot"
        modules = {"BIN/A.REL": b"first", "BIN/B.REL": b"second"}
        v = dataclasses.replace(versions.get("pal"), boot_size=len(boot),
                                exe_sha256=hashlib.sha256(boot).hexdigest())
        with tempfile.TemporaryDirectory() as tmp, \
                mock.patch.object(versions, "ROOT", Path(tmp)), \
                mock.patch.object(versions, "MODULE_COUNT", 2), \
                mock.patch.object(versions, "find_disc", return_value=None):
            with self.assertRaises(SystemExit):  # neither disc nor dump
                versions.read_disc(v)
            base = Path(tmp) / "baserom" / v.key
            (base / "BIN").mkdir(parents=True)
            (base / v.exe).write_bytes(boot)
            for path, data in modules.items():
                (base / path).write_bytes(data)
            (base / "manifest.json").write_text(json.dumps({"modules": {
                path: hashlib.sha256(data).hexdigest() for path, data in modules.items()}}))
            self.assertEqual(versions.read_disc(v), (boot, modules))
            (base / "BIN/B.REL").write_bytes(b"changed")
            with self.assertRaises(SystemExit):  # a module changed since the dump
                versions.read_disc(v)
            (base / "BIN/B.REL").write_bytes(b"second")
            (base / v.exe).write_bytes(b"another boot")
            with self.assertRaises(SystemExit):  # not this version's boot executable
                versions.read_disc(v)

    def test_compare_code_spans(self) -> None:
        # Exact match
        code1 = b"\x27\xbd\xff\xf0\xff\xb0\x00\x00"
        self.assertEqual(version_check.compare_code_spans(code1, code1), "exact")

        # JAL target differs (refs)
        jal1 = struct.pack("<I", 0x0C000001)
        jal2 = struct.pack("<I", 0x0C000002)
        self.assertEqual(version_check.compare_code_spans(jal1, jal2), "refs")

        # Instruction differs
        nop = struct.pack("<I", 0x00000000)
        add = struct.pack("<I", 0x00851020)
        self.assertEqual(version_check.compare_code_spans(nop, add), "differs")

    def test_bytematch_progress_report(self) -> None:
        self.assertTrue(gen_progress_report.check_reports())
        report_path = ROOT / "progress" / "report.json"
        self.assertTrue(report_path.is_file())
        with report_path.open(encoding="utf-8") as f:
            data = json.load(f)
        self.assertEqual(data.get("version"), 2)
        self.assertIn("measures", data)
        # The headline is the sum of the units of tools/function_units.py, and the
        # original assembly; the category c_source leaves that assembly out.
        summary = json.loads((ROOT / "config/units_summary.json").read_text(encoding="utf-8"))
        levels, boot = summary["levels"], summary["boot"]
        measures = data["measures"]
        sources = next(item for item in data["categories"] if item["id"] == "c_source")["measures"]
        assembly = handwritten_asm.read_rows()
        self.assertEqual(measures["total_code"], str(levels["code_bytes"] + boot["code_bytes"]))
        self.assertEqual(sources["matched_code"],
                         str(levels["matched_bytes"] + boot["matched_bytes"]))
        self.assertEqual(int(measures["matched_code"]),
                         int(sources["matched_code"]) + sum(int(row["bytes"]) for row in assembly))
        self.assertEqual(measures["total_functions"], levels["functions"] + boot["functions"])
        self.assertEqual(sources["matched_functions"],
                         levels["matched_functions"] + boot["matched_functions"])
        self.assertEqual(measures["matched_functions"], sources["matched_functions"]
                         + sum(not row["name"].startswith("frag_") for row in assembly))
        self.assertEqual(measures["total_units"], levels["units"] + boot["units"])
        self.assertEqual(len(data["units"]), levels["units"] + boot["units"])
        self.assertGreaterEqual(len(data["categories"]), 33)


if __name__ == "__main__":
    unittest.main()
