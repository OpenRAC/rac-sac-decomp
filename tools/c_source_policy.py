#!/usr/bin/env python3
"""Reject instruction injection and fixed-register bindings in C/C++ inputs.

The evidence of this project is the instruction the **compiler** produced.
A source that carries its own instructions -- inline assembly, a global
``asm`` block, a ``.word`` directive, a register variable -- is not C
evidence, whatever it compiles to.

An external assembler-name label on a file-scope declaration is allowed: it
only names an ELF symbol, it emits no instruction.  The name of a section or an
alias reaches the assembler unescaped, so it must be a plain name, and nothing
may be put into the code section by hand.

A reviewed public runtime-library target primitive (GCC longlong.h's __mips__
umul_ppmm) is accepted only in its exact upstream form: its template and
constraints are fixed and its operands are plain C expressions. The build
checks the preprocessed input too, so a macro cannot hide anything else.

The instruction helpers of AGENTS.md rule 8 are accepted in the same way: a
closed list of small assembly statements, each in one fixed text. A source that
uses one is a match but not pure C: ``instruction_helpers`` names the helpers of
a source, and the progress report counts those functions apart.

A system block of AGENTS.md also holds ordinary instructions. It is accepted in its
fixed text and only in the routines that the list names, and counts in the same way.

Adapted from ``OpenRAC/rac5-sm-decomp`` (GPL-3.0); see
``THIRD_PARTY_NOTICES.md``.
"""

from __future__ import annotations

import re

TOKEN = re.compile(
    r'(?P<comment>/\*.*?\*/|//[^\n]*)|'
    r'(?P<string>"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')|'
    r'(?P<word>[A-Za-z_$][A-Za-z0-9_$]*)|(?P<other>\S)', re.S)
ASM_NAMES = {"asm", "__asm", "__asm__"}
SYMBOL = re.compile(r'"[A-Za-z_][A-Za-z0-9_.$]*"\Z')
# A directive that hands bytes to the assembler.
DIRECTIVE = re.compile(r"(?<![\w.])\.\s*(word|byte|half|short|long|dword|4byte|2byte)\b",
                       re.I)
# Attributes whose string the compiler copies into the assembly as it stands.
NAMED_ATTRIBUTES = {"section", "__section__", "alias", "__alias__"}
PLAIN_NAME = re.compile(r'"(?!\.text)[A-Za-z0-9_.$]+"\Z')
# Public runtime-library target primitives retained unchanged from their upstream
# source, as AGENTS.md allows: (template, output constraints, input constraints).
# GCC longlong.h's __mips__ umul_ppmm is one multu that writes LO and HI.
RUNTIME_PRIMITIVES = (
    ('"multu %2,%3"', ('"=l"', '"=h"'), ('"d"', '"d"')),
)

# The instruction helpers of AGENTS.md rule 8, each in its only accepted text:
# name -> (volatile, template, output constraints, input constraints). They hold
# instructions of the R5900 that no compiler route of this project emits from C,
# and the absolute value and the square root of the engine's own math library. The
# number of a kernel call goes with its syscall, which reads it from $3.
INSTRUCTION_HELPERS = {
    # abs.s; retail does not move code across it, as it would across fabsf.
    "EeAbs": (True, r'"abs.s %0,%1"', ('"=f"',), ('"f"',)),
    # sqrt.s without the comparison and the library call that follow it in sqrtf.
    "EeSqrt": (True, r'"nop\n\tnop\n\tsqrt.s %0,%1"', ('"=f"',), ('"f"',)),
    # rsqrt.s, a division by a square root.
    "EeRsqrt": (True, r'"nop\n\tnop\n\trsqrt.s %0,%1,%2"', ('"=f"',), ('"f"', '"f"')),
    # A dot product through the floating-point accumulator.
    "EeDot3": (False, r'"mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"',
               ('"=f"',), ('"f"',) * 6),
    # The system instructions of the libraries: memory and pipeline barriers of the
    # processor, the interrupt switch, two system control registers, a kernel call.
    "EeSync": (True, '"sync"', (), ()),
    "EeSyncP": (True, '"sync.p"', (), ()),
    "EeEnableInterrupts": (True, '"ei"', (), ()),
    "EeDisableInterrupts": (True, '"di"', (), ()),
    "EeCount": (True, '"mfc0 %0,$9"', ('"=r"',), ()),
    "EeStatus": (True, '"mfc0 %0,$12"', ('"=r"',), ()),
    "EeSyscall": (True, r'"li $3,%0\n\tsyscall"', (), ('"i"',)),
    "EeSyscallResult": (True, r'"li $3,%1\n\tsyscall\n\tmove %0,$2"', ('"=r"',), ('"i"',),
                        ('"$2"', '"$3"')),
    "EeDisableInterruptsStatus": (True, r'"di\n\tsync.p\n\tmfc0 %0,$12"', ('"=r"',), ()),
    "EeSetStatus": (True, '"mtc0 %0,$12"', (), ('"r"',)),
    "EeSetWired": (True, '"mtc0 %z0,$6"', (), ('"rJ"',)),
    "EeSetErrorEpcToReturn": (True, '"mtc0 $31,$30"', (), ()),
    "EeExceptionReturn": (True, r'".set noreorder\n\teret\n\t.set reorder"', (), ()),
    "EeBreak": (True, '"break 0,1"', (), ()),
    "EeTrap": (True, '"teq $0,$0"', (), ()),
    # One operation of the data cache, the tag it reads, and the status of the vector units.
    "EeCache": (True, '"cache %0,%1(%2)"', (), ('"i"', '"i"', '"r"')),
    "EeTagLo": (True, '"mfc0 %0,$28"', ('"=r"',), ()),
    "EeVectorStatus": (True, '"cfc2.ni %0,$vi29"', ('"=r"',), ()),
    # The global pointer. A library keeps its own for its callbacks and changes it around
    # a call, so the data reached through it changes too: "memory".
    "EeGetGp": (True, '"move %0,$28"', ('"=r"',), ()),
    "EeStoreGp": (True, '"sw $28,%0"', ('"=m"',), ()),
    "EeStoreGpClobber": (True, '"sw $28,%0"', ('"=m"',), (), ('"memory"',)),
    "EeLoadGp": (True, '"lw $28,%0"', (), ('"m"',), ('"memory"',)),
    "EeSetGp": (True, '"move $28,%0"', (), ('"r"',), ('"memory"',)),
    "EeSwapGp": (True, r'"move %0,$28\n\tmove $28,%1"', ('"=&r"',), ('"r"',), ('"memory"',)),
    "EeSwapInGp": (True, r'"move %0,$28\n\tlw $28,%1"', ('"=&r"',), ('"m"',)),
    # The same count, without the nop that the assembler adds behind it; the same status.
    "EeCycles": (True, r'".set noreorder\n\tmfc0 %0,$9\n\t.set reorder"', ('"=r"',), ()),
    "EeVuStatus": (True, r'".set noreorder\n\tcfc2.ni %0,$vi29\n\t.set reorder"', ('"=r"',), ()),
    # The global pointer in a place whose address is in a register. The load has the
    # delay slot that the retail code leaves empty.
    "EeStoreGpAt": (True, '"sw $28,0(%0)"', (), ('"r"',), ('"memory"',)),
    "EeLoadGpFrom": (True, r'".set noreorder\n\tlw $28,0(%0)\n\tnop\n\t.set reorder"',
                     (), ('"r"',), ('"memory"',)),
    # The control registers of the vector units: reset and stop, program counter, start
    # address, and the start of the program at that address.
    "EeVectorControl": (True, r'".set noreorder\n\tcfc2.ni %0,$vi28\n\t.set reorder"',
                        ('"=r"',), ()),
    "EeVectorCounter": (True, r'".set noreorder\n\tcfc2.ni %0,$vi26\n\t.set reorder"',
                        ('"=r"',), ()),
    "EeSetVectorControl": (True, '"ctc2.ni %0,$vi28"', (), ('"r"',)),
    "EeSetVectorStart": (True, '"ctc2.ni %0,$vi27"', (), ('"r"',)),
    "EeVectorStart": (True, '"vcallmsr $vi27"', (), ()),
    # A vector program with its argument and its answer: the test of a sphere against the view.
    "EeVuTestSphere": (True, r'".set noreorder\n\tlqc2 $vf1,0(%1)\n\t'
                             r'vcallms aglPs2VU0Render_TestSphere\n\tcfc2.i %0,$vi1\n\t'
                             r'.set reorder"', ('"=r"',), ('"r"',)),
    # Operations of the 128-bit multimedia unit: count of leading sign bits, interleave, pack.
    "EePlzcw": (False, '"plzcw %0,%1"', ('"=r"',), ('"r"',)),
    "EePextlw": (False, '"pextlw %0,%1,%2"', ('"=r"',), ('"r"', '"r"')),
    "EePpach": (False, '"ppach %0,$0,%1"', ('"=r"',), ('"r"',)),
    "EePcpyld": (False, '"pcpyld %0,%1,%2"', ('"=r"',), ('"r"', '"r"')),
    # One operation of the vector unit VU0 on registers that the compiler chooses, class j of
    # docs/toolchains/linelabels-vu.patch. Loads and stores of vectors are plain C.
    "EeVuAdd": (False, '"vadd.xyzw %0,%1,%2"', ('"=j"',), ('"j"', '"j"')),
    "EeVuSub": (False, '"vsub.xyzw %0,%1,%2"', ('"=j"',), ('"j"', '"j"')),
    "EeVuMul": (False, '"vmul.xyzw %0,%1,%2"', ('"=j"',), ('"j"', '"j"')),
    "EeVuMax": (False, '"vmax.xyzw %0,%1,%2"', ('"=j"',), ('"j"', '"j"')),
    "EeVuMin": (False, '"vmini.xyzw %0,%1,%2"', ('"=j"',), ('"j"', '"j"')),
    "EeVuMaxZero": (False, '"vmaxx.xyzw %0,%1,$vf0x"', ('"=j"',), ('"j"',)),
    "EeVuMinOne": (False, '"vminiw.xyzw %0,%1,$vf0w"', ('"=j"',), ('"j"',)),
    "EeVuNeg": (False, '"vsub.xyzw %0,$vf0,%1"', ('"=j"',), ('"j"',)),
    "EeVuMulX": (False, '"vmulx.xyzw %0,%1,%2x"', ('"=j"',), ('"j"', '"j"')),
    "EeVuAddX": (False, '"vaddx.xyzw %0,%1,%2x"', ('"=j"',), ('"j"', '"j"')),
    "EeVuSubX": (False, '"vsubx.xyzw %0,%1,%2x"', ('"=j"',), ('"j"', '"j"')),
    # A float on its way to a vector register: its bits, then the register.
    "EeVuFloatBits": (False, '"mfc1 %0,%1"', ('"=d"',), ('"f"',)),
    "EeVuFromBits": (False, '"qmtc2.ni %1,%0"', ('"=j"',), ('"d"',)),
    # Operations through the accumulator: a + b * s, a vector through the axes of a matrix,
    # the same with its translation, the cross product, a step from one vector to another.
    "EeVuMAddX": (False, r'"vadda.xyzw ACC,$vf0,%1\n\tvmaddx.xyzw %0,%2,%3x"', ('"=j"',),
                  ('"j"',) * 3),
    "EeVuRotate": (False, r'"vmulax.xyz ACC,%2,%1x\n\tvmadday.xyz ACC,%3,%1y\n\t'
                   r'vmaddz.xyz %0,%4,%1z"', ('"=j"',), ('"j"',) * 4),
    "EeVuTransform": (False, r'"vmulaw.xyz ACC,%5,$vf0w\n\tvmaddax.xyz ACC,%2,%1x\n\t'
                      r'vmadday.xyz ACC,%3,%1y\n\tvmaddz.xyz %0,%4,%1z"', ('"=j"',),
                      ('"j"',) * 5),
    "EeVuCross": (False, r'"vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\t'
                  r'vopmsub.xyz %0,%2,%1"', ('"=j"',), ('"j"', '"j"')),
    "EeVuLerp": (True, r'"mfc1 $8,%2\n\tqmtc2.ni $8,$vf8\n\tvadda.xyz ACC,%0,$vf0\n\t'
                 r'vmsubax.xyz ACC,%0,$vf8x\n\tvmaddx.xyz %0,%1,$vf8x"', ('"=j"',),
                 ('"j"', '"f"', '"0"'), ('"$8"', '"$vf8"')),
}

# Sequences of the vector unit VU0 that the retail code holds as one statement: Sony's vector
# library, the engine's product of two placements, and the libraries' save and restore of the
# unit. name -> (instructions, output constraints, input constraints, clobbers). They hold only
# instructions of the unit, and the mfc1 or mtc1 that moves a float into or out of it.
VU0_SEQUENCES = {
    "EeVu0ApplyMatrix": (
        "lqc2 $vf4,0(%1)\nlqc2 $vf5,0x10(%1)\nlqc2 $vf6,0x20(%1)\nlqc2 $vf7,0x30(%1)\n"
        "lqc2 $vf8,0(%2)\nvmulax.xyzw ACC,$vf4,$vf8x\nvmadday.xyzw ACC,$vf5,$vf8y\n"
        "vmaddaz.xyzw ACC,$vf6,$vf8z\nvmaddw.xyzw $vf9,$vf7,$vf8w\nsqc2 $vf9,0(%0)",
        (), ("r",) * 3, ("memory",)),
    "EeVu0OuterProduct": (
        "lqc2 $vf4,0(%1)\nlqc2 $vf5,0(%2)\nvopmula.xyz ACC,$vf4,$vf5\n"
        "vopmsub.xyz $vf6,$vf5,$vf4\nvsub.w $vf6,$vf6,$vf6\nsqc2 $vf6,0(%0)",
        (), ("r",) * 3, ("memory",)),
    "EeVu0InnerProduct": (
        "lqc2 $vf4,0(%1)\nlqc2 $vf5,0(%2)\nvmul.xyz $vf5,$vf4,$vf5\nvaddy.x $vf5,$vf5,$vf5y\n"
        "vaddz.x $vf5,$vf5,$vf5z\nqmfc2.ni $2,$vf5\nmtc1 $2,%0",
        ("=f",), ("r",) * 2, ("$2",)),
    "EeVu0Normalize": (
        "lqc2 $vf4,0(%1)\nvmul.xyz $vf5,$vf4,$vf4\nvaddy.x $vf5,$vf5,$vf5y\n"
        "vaddz.x $vf5,$vf5,$vf5z\nvsqrt Q,$vf5x\nvwaitq\nvaddq.x $vf5,$vf0,Q\nvnop\nvnop\n"
        "vdiv Q,$vf0w,$vf5x\nvsub.xyzw $vf6,$vf0,$vf0\nvwaitq\nvmulq.xyz $vf6,$vf4,Q\n"
        "sqc2 $vf6,0(%0)",
        (), ("r",) * 2, ("memory",)),
    "EeVu0DivVector": (
        "lqc2 $vf4,0(%1)\nmfc1 $8,%2\nqmtc2.ni $8,$vf5\nvdiv Q,$vf0w,$vf5x\nvwaitq\n"
        "vmulq.xyzw $vf4,$vf4,Q\nsqc2 $vf4,0(%0)",
        (), ("r", "r", "f"), ("$8", "memory")),
    "EeVu0DivVectorXYZ": (
        "lqc2 $vf4,0(%1)\nmfc1 $8,%2\nqmtc2.ni $8,$vf5\nvdiv Q,$vf0w,$vf5x\nvwaitq\n"
        "vmulq.xyz $vf4,$vf4,Q\nsqc2 $vf4,0(%0)",
        (), ("r", "r", "f"), ("$8", "memory")),
    "EeVu0InterVector": (
        "lqc2 $vf4,0(%1)\nlqc2 $vf5,0(%2)\nmfc1 $8,%3\nqmtc2.ni $8,$vf6\n"
        "vaddw.x $vf7,$vf0,$vf0w\nvsub.x $vf8,$vf7,$vf6\nvmulax.xyzw ACC,$vf4,$vf6x\n"
        "vmaddx.xyzw $vf9,$vf5,$vf8x\nsqc2 $vf9,0(%0)",
        (), ("r", "r", "r", "f"), ("$8", "memory")),
    "EeVu0InterVectorXYZ": (
        "lqc2 $vf4,0(%1)\nlqc2 $vf5,0(%2)\nmfc1 $8,%3\nqmtc2.ni $8,$vf6\nvmove.w $vf9,$vf4\n"
        "vaddw.x $vf7,$vf0,$vf0w\nvsub.x $vf8,$vf7,$vf6\nvmulax.xyz ACC,$vf4,$vf6x\n"
        "vmaddx.xyz $vf9,$vf5,$vf8x\nsqc2 $vf9,0(%0)",
        (), ("r", "r", "r", "f"), ("$8", "memory")),
    "EeVu0AddVector": (
        "lqc2 $vf4,0(%1)\nlqc2 $vf5,0(%2)\nvadd.xyzw $vf6,$vf4,$vf5\nsqc2 $vf6,0(%0)",
        (), ("r",) * 3, ("memory",)),
    "EeVu0SubVector": (
        "lqc2 $vf4,0(%1)\nlqc2 $vf5,0(%2)\nvsub.xyzw $vf6,$vf4,$vf5\nsqc2 $vf6,0(%0)",
        (), ("r",) * 3, ("memory",)),
    "EeVu0MulVector": (
        "lqc2 $vf4,0(%1)\nlqc2 $vf5,0(%2)\nvmul.xyzw $vf6,$vf4,$vf5\nsqc2 $vf6,0(%0)",
        (), ("r",) * 3, ("memory",)),
    "EeVu0ScaleVector": (
        "lqc2 $vf4,0(%1)\nmfc1 $8,%2\nqmtc2.ni $8,$vf5\nvmulx.xyzw $vf6,$vf4,$vf5x\n"
        "sqc2 $vf6,0(%0)",
        (), ("r", "r", "f"), ("$8", "memory")),
    "EeVu0ScaleVectorXYZ": (
        "lqc2 $vf4,0(%1)\nmfc1 $8,%2\nqmtc2.ni $8,$vf5\nvmulx.xyz $vf4,$vf4,$vf5x\n"
        "sqc2 $vf4,0(%0)",
        (), ("r", "r", "f"), ("$8", "memory")),
    "EeVu0UnitMatrix": (
        "vsub.xyzw $vf4,$vf0,$vf0\nvadd.w $vf4,$vf4,$vf0\nvmr32.xyzw $vf5,$vf4\n"
        "vmr32.xyzw $vf6,$vf5\nvmr32.xyzw $vf7,$vf6\nsqc2 $vf4,0x30(%0)\nsqc2 $vf5,0x20(%0)\n"
        "sqc2 $vf6,0x10(%0)\nsqc2 $vf7,0(%0)",
        (), ("r",), ("memory",)),
    "EeVu0ClampVector": (
        "mfc1 $8,%2\nmfc1 $9,%3\nlqc2 $vf6,0(%1)\nqmtc2.ni $8,$vf4\nqmtc2.ni $9,$vf5\n"
        "vmaxx.xyzw $vf6,$vf6,$vf4x\nvminix.xyzw $vf6,$vf6,$vf5x\nsqc2 $vf6,0(%0)",
        (), ("r", "r", "f", "f"), ("$8", "$9", "memory")),
    "EeVu0FTOI4Vector": (
        "lqc2 $vf4,0(%1)\nvftoi4.xyzw $vf5,$vf4\nsqc2 $vf5,0(%0)",
        (), ("r",) * 2, ("memory",)),
    "EeVu0FTOI0Vector": (
        "lqc2 $vf4,0(%1)\nvftoi0.xyzw $vf5,$vf4\nsqc2 $vf5,0(%0)",
        (), ("r",) * 2, ("memory",)),
    "EeVu0ITOF4Vector": (
        "lqc2 $vf4,0(%1)\nvitof4.xyzw $vf5,$vf4\nsqc2 $vf5,0(%0)",
        (), ("r",) * 2, ("memory",)),
    "EeVu0ITOF0Vector": (
        "lqc2 $vf4,0(%1)\nvitof0.xyzw $vf5,$vf4\nsqc2 $vf5,0(%0)",
        (), ("r",) * 2, ("memory",)),
    "EeVu0Perspective": (
        ".set noreorder\nlqc2 $vf4,0(%1)\nlqc2 $vf5,0x10(%1)\nlqc2 $vf6,0x20(%1)\n"
        "lqc2 $vf7,0x30(%1)\nlqc2 $vf8,0(%2)\nvmulax.xyzw ACC,$vf4,$vf8x\n"
        "vmadday.xyzw ACC,$vf5,$vf8y\nvmaddaz.xyzw ACC,$vf6,$vf8z\n"
        "vmaddw.xyzw $vf9,$vf7,$vf8w\nvdiv Q,$vf0w,$vf9w\nvwaitq\nvmulq.xyz $vf9,$vf9,Q\n"
        "sqc2 $vf9,0(%0)\n.set reorder",
        (), ("r",) * 3, ("memory",)),
    "EeVu0PerspectiveFixed": (
        ".set noreorder\nlqc2 $vf4,0(%1)\nlqc2 $vf5,0x10(%1)\nlqc2 $vf6,0x20(%1)\n"
        "lqc2 $vf7,0x30(%1)\nlqc2 $vf8,0(%2)\nvmulax.xyzw ACC,$vf4,$vf8x\n"
        "vmadday.xyzw ACC,$vf5,$vf8y\nvmaddaz.xyzw ACC,$vf6,$vf8z\n"
        "vmaddw.xyzw $vf9,$vf7,$vf8w\nvdiv Q,$vf0w,$vf9w\nvwaitq\nvmulq.xyz $vf9,$vf9,Q\n"
        "vftoi4.xyz $vf9,$vf9\nsqc2 $vf9,0(%0)\n.set reorder",
        (), ("r",) * 3, ("memory",)),
    "EeVu0MulPlacement": (
        "lqc2 $vf4,0(%2)\nlqc2 $vf5,0x10(%2)\nlqc2 $vf6,0x20(%2)\nlqc2 $vf7,0x30(%2)\n"
        "lqc2 $vf8,0(%1)\nlqc2 $vf9,0x10(%1)\nlqc2 $vf10,0x20(%1)\nlqc2 $vf11,0x30(%1)\n"
        "vmulax.xyz ACC,$vf4,$vf8x\nvmadday.xyz ACC,$vf5,$vf8y\nvmaddz.xyz $vf8,$vf6,$vf8z\n"
        "vmulax.xyz ACC,$vf4,$vf9x\nvmadday.xyz ACC,$vf5,$vf9y\nvmaddz.xyz $vf9,$vf6,$vf9z\n"
        "vmulax.xyz ACC,$vf4,$vf10x\nvmadday.xyz ACC,$vf5,$vf10y\n"
        "vmaddz.xyz $vf10,$vf6,$vf10z\nvmulaw.xyz ACC,$vf7,$vf0w\n"
        "vmaddax.xyz ACC,$vf4,$vf11x\nvmadday.xyz ACC,$vf5,$vf11y\n"
        "vmaddz.xyz $vf11,$vf6,$vf11z\nsqc2 $vf8,0(%0)\nsqc2 $vf9,0x10(%0)\n"
        "sqc2 $vf10,0x20(%0)\nsqc2 $vf11,0x30(%0)",
        (), ("r",) * 3, ("memory",)),
}
VU0_SEQUENCES["EeVu0LoadFloats"] = (
    "\n".join(f"lqc2 $vf{n},{f'0x{n * 16:X}' if n else 0}(%0)" for n in range(32)),
    (), ("r",), ())
VU0_SEQUENCES["EeVu0SaveFloats"] = (
    "\n".join(f"sqc2 $vf{n},{f'0x{n * 16:X}' if n else 0}(%0)" for n in range(32)),
    (), ("r",), ("memory",))
# The reads of its control registers, one instruction each: flag words, special
# registers and integer registers.
VU0_SEQUENCES.update({
    f"EeVu0Get{name}": (f"cfc2.ni %0,$vi{number}", ("=r",), (), ())
    for name, number in (("Status", 16), ("Mac", 17), ("Clip", 18), ("R", 20), ("I", 21),
                         ("Q", 22), *((f"Vi{n}", n) for n in range(16)))})
# The writes of its control registers, one instruction each.
VU0_SEQUENCES.update({
    "EeVu0SetStatus": ("ctc2.ni %0,$vi16", (), ("r",), ()),
    "EeVu0SetClip": ("ctc2.ni %0,$vi18", (), ("r",), ()),
    "EeVu0SetR": ("ctc2.ni %0,$vi20", (), ("r",), ()),
    "EeVu0SetI": ("ctc2.ni %0,$vi21", (), ("r",), ()),
    "EeVu0SetQ": ("ctc2.ni %0,$vi22", (), ("r",), ()),
    "EeVu0SetVi0": ("ctc2.ni %0,$vi0", (), ("r",), ()),
    "EeVu0SetVi1": ("ctc2.ni %0,$vi1", (), ("r",), ()),
    "EeVu0SetVi2": ("ctc2.ni %0,$vi2", (), ("r",), ()),
    "EeVu0SetVi3": ("ctc2.ni %0,$vi3", (), ("r",), ()),
    "EeVu0SetVi4": ("ctc2.ni %0,$vi4", (), ("r",), ()),
    "EeVu0SetVi5": ("ctc2.ni %0,$vi5", (), ("r",), ()),
    "EeVu0SetVi6": ("ctc2.ni %0,$vi6", (), ("r",), ()),
    "EeVu0SetVi7": ("ctc2.ni %0,$vi7", (), ("r",), ()),
    "EeVu0SetVi8": ("ctc2.ni %0,$vi8", (), ("r",), ()),
    "EeVu0SetVi9": ("ctc2.ni %0,$vi9", (), ("r",), ()),
    "EeVu0SetVi10": ("ctc2.ni %0,$vi10", (), ("r",), ()),
    "EeVu0SetVi11": ("ctc2.ni %0,$vi11", (), ("r",), ()),
    "EeVu0SetVi12": ("ctc2.ni %0,$vi12", (), ("r",), ()),
    "EeVu0SetVi13": ("ctc2.ni %0,$vi13", (), ("r",), ()),
    "EeVu0SetVi14": ("ctc2.ni %0,$vi14", (), ("r",), ()),
    "EeVu0SetVi15": ("ctc2.ni %0,$vi15", (), ("r",), ()),
})
INSTRUCTION_HELPERS.update({
    name: (True, '"' + text.replace("\n", r"\n\t") + '"',
           *(tuple(f'"{item}"' for item in items) for items in operands))
    for name, (text, *operands) in VU0_SEQUENCES.items()})

# System blocks (AGENTS.md, "System blocks"): statements that also hold ordinary
# instructions, each only in the named routines of the console's libraries and of the
# movie library, where the retail code shows one unscheduled statement and no form in C
# matches. docs/system-blocks.md has the evidence of each, and says what a statement
# may not hold. Not a list to extend for code of the game.
_CLEAR = [f"sq $0,{f'0x{n:X}' if n else 0}(%0)" for n in (*range(0, 0x1C0, 16),
                                                          *range(0x200, 0x280, 16))]
_WIDEN = [line for n in range(0x1C0, 0x200, 16)
          for line in (f"lw $8,0x{n:X}(%0)", f"sd $8,0x{n:X}(%0)", f"sd $0,0x{n + 8:X}(%0)")]


def _text(*lines: str) -> str:
    """The template of a statement with these lines, as the source writes it."""
    return '"' + r"\n\t".join(lines) + '"'


_COPY = ("func_001270B0",)
_UNALIGNED = ("func_001270B0", "func_00120250")
_FILL = ("func_001278F8", "func_00127B28")
# name -> (routines, volatile, template, output constraints, input constraints, clobbers)
SYSTEM_BLOCKS = {
    "EeCopyVector": (("sceVu0CopyVector", "func_001797A0"), True,
                     _text("lq $6,0(%1)", "sq $6,0(%0)"), (), ('"r"', '"r"'),
                     ('"$6"', '"memory"')),
    "EeCopyMatrix": (("sceVu0CopyMatrix", "func_001797F0"), True,
                     _text("lq $6,0(%1)", "lq $7,0x10(%1)", "lq $8,0x20(%1)", "lq $9,0x30(%1)",
                           "sq $6,0(%0)", "sq $7,0x10(%0)", "sq $8,0x20(%0)", "sq $9,0x30(%0)"),
                     (), ('"r"', '"r"'), ('"$6"', '"$7"', '"$8"', '"$9"', '"memory"')),
    "EeTransposeMatrix": (("sceVu0TransposeMatrix", "func_001792E0"), True,
                     _text("lq $8,0(%1)", "lq $9,0x10(%1)", "lq $10,0x20(%1)", "lq $11,0x30(%1)",
                           "pextlw $12,$9,$8", "pextuw $13,$9,$8", "pextlw $14,$11,$10",
                           "pextuw $15,$11,$10", "pcpyld $8,$14,$12", "pcpyud $9,$12,$14",
                           "pcpyld $10,$15,$13", "pcpyud $11,$13,$15", "sq $8,0(%0)",
                           "sq $9,0x10(%0)", "sq $10,0x20(%0)", "sq $11,0x30(%0)"), (),
                     ('"r"', '"r"'),
                     ('"$8"', '"$9"', '"$10"', '"$11"', '"$12"', '"$13"', '"$14"', '"$15"',
                      '"memory"')),
    "EeInversMatrix": (("sceVu0InversMatrix", "func_00179368"), True,
                     _text("lq $8,0(%1)", "lq $9,0x10(%1)", "lq $10,0x20(%1)",
                           "lqc2 $vf4,0x30(%1)", "vmove.xyzw $vf5,$vf4",
                           "vsub.xyz $vf4,$vf4,$vf4", "vmove.xyzw $vf9,$vf4", "qmfc2.ni $11,$vf4",
                           "pextlw $12,$9,$8", "pextuw $13,$9,$8", "pextlw $14,$11,$10",
                           "pextuw $15,$11,$10", "pcpyld $8,$14,$12", "pcpyud $9,$12,$14",
                           "pcpyld $10,$15,$13", "qmtc2.ni $8,$vf6", "qmtc2.ni $9,$vf7",
                           "qmtc2.ni $10,$vf8", "vmulax.xyz ACC,$vf6,$vf5x",
                           "vmadday.xyz ACC,$vf7,$vf5y", "vmaddz.xyz $vf4,$vf8,$vf5z",
                           "vsub.xyz $vf4,$vf9,$vf4", "sq $8,0(%0)", "sq $9,0x10(%0)",
                           "sq $10,0x20(%0)", "sqc2 $vf4,0x30(%0)"), (),
                     ('"r"', '"r"'),
                     ('"$8"', '"$9"', '"$10"', '"$11"', '"$12"', '"$13"', '"$14"', '"$15"',
                      '"memory"')),
    "EeTransMatrix": (("sceVu0TransMatrix", "func_00179720"), True,
                     _text("lqc2 $vf4,0(%2)", "lqc2 $vf5,0x30(%1)", "lq $7,0(%1)",
                           "lq $8,0x10(%1)", "lq $9,0x20(%1)", "vadd.xyz $vf5,$vf5,$vf4",
                           "sq $7,0(%0)", "sq $8,0x10(%0)", "sq $9,0x20(%0)",
                           "sqc2 $vf5,0x30(%0)"), (),
                     ('"r"', '"r"', '"r"'), ('"$7"', '"$8"', '"$9"', '"memory"')),
    "EeVu0Reset": (("sceVpu0Reset", "func_0017A738"), True,
                   _text(".set noreorder", "cfc2.ni $8,$vi28", "ori $8,$8,2",
                         "ctc2.ni $8,$vi28", "sync.p", ".set reorder"), (), (), ('"$8"',)),
    "EeVu1Reset": (("sceGsResetPath_FE",), True,
                   _text(".set noreorder", "sync", "cfc2.ni %0,$vi28", "ori %0,%0,0x200",
                         "ctc2.ni %0,$vi28", "sync.p", ".set reorder"), (), ('"r"',), ()),
    "EeClearContext": (("func_00191EA0",), True,
                       _text(*_CLEAR, "sll $8,%1,0", "sd $8,0x40(%0)", *_WIDEN), (),
                       ('"r"', '"r"'), ('"$8"', '"memory"')),
    "EeReadTimer": (("func_0019B6A8",), True,
                    _text(".set noreorder", "lwu %0,0(%1)", "lw $8,0x10(%1)", "ld $10,%2",
                          "andi $9,$8,0x800", "beqz $9,1f", "addiu $9,$0,2", "lwu %0,0(%1)",
                          "daddiu $10,$10,1", "1:", "andi $8,$8,3", "dsll $10,$10,16",
                          "movz $9,$0,$8", "or %0,%0,$10", "dsllv $9,$9,$8", "dsllv %0,%0,$9",
                          ".set reorder"), ('"=&r"',), ('"r"', '"m"'),
                    ('"$8"', '"$9"', '"$10"')),
    "EeNop": (("func_00176358", "func_00176368", "func_00176378"), True,
              _text(".set noreorder", "nop", ".set reorder"), (), (), ()),
    "EeStoreQuad": (_COPY + _FILL, False, '"sq %1,%0"', ('"=m"',), ('"r"',), ()),
    "EeStoreWordUnaligned": (_FILL, False, _text("swl %1,3(%0)", "swr %1,0(%0)"), (),
                             ('"r"', '"r"'), ('"memory"',)),
    "EeLoadLong": (_COPY, False, '"ld %0,%1"', ('"=r"',), ('"m"',), ()),
    "EeLoadLowLong": (_COPY, False, '"ld %0,%1"', ('"=r"',), ('"m"', '"0"'), ()),
    "EeLoadWordLeft": (_COPY, False, '"lwl %0,%1"', ('"=r"',), ('"m"',), ()),
    "EeLoadWordRight": (_COPY, False, '"lwr %0,%1"', ('"=r"',), ('"m"', '"0"'), ()),
    "EeLoadLongLeft": (_UNALIGNED, False, '"ldl %0,%1"', ('"=r"',), ('"m"',), ()),
    "EeLoadLongRight": (_UNALIGNED, False, '"ldr %0,%1"', ('"=r"',), ('"m"', '"0"'), ()),
    "EePrefetch": (_COPY, True, '"pref 0,%0"', (), ('"m"',), ()),
    "EeNopPair": (_COPY, True, _text("nop", "nop"), (), (), ()),
}
# The one variable that a source binds to a register: routine -> its declaration.
FIXED_REGISTERS = {"func_0019CCD0": ("register", "int", "index", "__asm__", "(", '"$25"', ")", ";")}
# The one source that names the width in which a register is saved ("Single cases" in
# docs/inferred-forms.md): routine -> the text behind the word __attribute__.
SAVE_WIDTHS = {"Render__11ApeInstance": "((register_precision($20,128)))"}


def _operand_end(tokens: list, at: int) -> int | None:
    """Index after the parenthesized C operand that starts at TOKENS[AT]."""
    if at >= len(tokens) or tokens[at][0] != "(":
        return None
    depth = 0
    for index in range(at, len(tokens)):
        match = tokens[index]
        value = match[0]
        if (match.lastgroup == "string" or value in ASM_NAMES
                or value in ("{", "}", ";", "#")):
            return None
        if value == "(":
            depth += 1
        elif value == ")":
            depth -= 1
            if depth == 0:
                return index + 1
    return None


def _operands_end(tokens: list, at: int, constraints: tuple[str, ...]) -> int | None:
    """Index after `"c" (expr), ...` operands with exactly these constraints."""
    for number, constraint in enumerate(constraints):
        if number:
            if at >= len(tokens) or tokens[at][0] != ",":
                return None
            at += 1
        if at >= len(tokens) or tokens[at][0] != constraint:
            return None
        end = _operand_end(tokens, at + 1)
        if end is None:
            return None
        at = end
    return at


def _fixed_statement(tokens: list, at: int, template: str, outputs: tuple[str, ...],
                     inputs: tuple[str, ...], clobbers: tuple[str, ...] = ()) -> bool:
    """Whether TOKENS[AT] opens an asm statement of exactly this template, constraints, clobbers."""
    end = at + 1
    while end < len(tokens) and tokens[end][0].startswith('"'):
        end += 1    # C joins the parts of a long template
    text = "".join(item[0][1:-1] for item in tokens[at + 1:end])
    if end >= len(tokens) or tokens[at][0] != "(" or f'"{text}"' != template:
        return False
    if tokens[end][0] != ":":
        return tokens[end][0] == ")" and not outputs and not inputs
    end = _operands_end(tokens, end + 1, outputs)
    if end is None or end >= len(tokens):
        return False
    if not inputs and not clobbers:
        return bool(outputs) and tokens[end][0] == ")"
    if tokens[end][0] != ":":
        return False
    end = _operands_end(tokens, end + 1, inputs)
    if end is None:
        return False
    wanted = [mark for name in clobbers for mark in (",", name)]
    wanted[:1] = [":"] * bool(clobbers)
    return [item[0] for item in tokens[end:end + len(wanted) + 1]] == [*wanted, ")"]


def runtime_primitive(tokens: list, index: int) -> bool:
    """Whether the asm word at TOKENS[INDEX] starts a reviewed upstream primitive."""
    return any(_fixed_statement(tokens, index + 1, *form) for form in RUNTIME_PRIMITIVES)


def system_block(tokens: list, index: int, unit: str = "") -> str:
    """The name of the system block that the asm word at TOKENS[INDEX] starts, or "".

    With a UNIT, only when the block belongs to that routine.
    """
    volatile = index + 1 < len(tokens) and tokens[index + 1][0] == "__volatile__"
    for name, (units, is_volatile, *form) in SYSTEM_BLOCKS.items():
        if ((not unit or unit in units) and volatile == is_volatile
                and _fixed_statement(tokens, index + 1 + volatile, *form)):
            return name
    return ""


def fixed_register(tokens: list, index: int, unit: str) -> bool:
    """Whether TOKENS[INDEX] is a word of the one bound variable that UNIT may declare."""
    form = FIXED_REGISTERS.get(unit)
    if not form or tokens[index][0] not in form:
        return False
    start = index - form.index(tokens[index][0])
    return start >= 0 and tuple(item[0] for item in tokens[start:start + len(form)]) == form


def instruction_helper(tokens: list, index: int) -> str:
    """The name of the instruction helper that the asm word at TOKENS[INDEX] starts, or ""."""
    volatile = index + 1 < len(tokens) and tokens[index + 1][0] == "__volatile__"
    for name, (is_volatile, *form) in INSTRUCTION_HELPERS.items():
        if volatile == is_volatile and _fixed_statement(tokens, index + 1 + volatile, *form):
            return name
    return ""


def instruction_helpers(source: str) -> set[str]:
    """The names of the instruction helpers and system blocks in SOURCE; empty for pure C."""
    if "asm" not in source:
        return set()
    tokens = [m for m in TOKEN.finditer(source) if m.lastgroup != "comment"]
    return {name for index, match in enumerate(tokens) if match[0] in ASM_NAMES
            for name in [instruction_helper(tokens, index) or system_block(tokens, index)]
            if name}


def plain_attribute(tokens: list, index: int) -> bool:
    """Whether each string of the attribute at TOKENS[INDEX] is one plain section or alias name."""
    depth = 0
    for at in range(index + 1, len(tokens)):
        value = tokens[at][0]
        if tokens[at].lastgroup == "string":
            around = [item[0] for item in tokens[at - 2:at + 2]]
            if (around[0] not in NAMED_ATTRIBUTES or around[1] != "(" or around[3:] != [")"]
                    or not PLAIN_NAME.fullmatch(value)):
                return False
        elif value == "(":
            depth += 1
        elif value == ")":
            depth -= 1
        if depth <= 0:
            break
    return True


def save_width_error(tokens: list, index: int, unit: str) -> bool:
    """Whether the attribute at TOKENS[INDEX] names a save width that UNIT may not use."""
    end = index + 1
    while end < len(tokens) and tokens[end][0] != ";" and tokens[end][0] != "{":
        end += 1
    text = "".join(item[0] for item in tokens[index + 1:end])
    return "register_precision" in text and text != SAVE_WIDTHS.get(unit)


def policy_errors(source: str, unit: str = "") -> list[str]:
    """Return source-line diagnostics, ignoring comments and literal contents.

    UNIT is the routine of the source; without it, no system block is accepted.
    """
    # C joins escaped newlines before tokenization, including inside identifiers.
    text = re.sub(r'\\\r?\n', '', source)
    # Line markers and includes do not belong to the following declaration.
    text = re.sub(r'(?m)^[ \t]*#[ \t]*(?:(?:line[ \t]+)?\d+|include\b)[^\n]*', '', text)
    problems: list[str] = []

    for number, line in enumerate(text.splitlines(), 1):
        if DIRECTIVE.search(line):
            problems.append(f"line {number}: an assembler directive is not C evidence")

    tokens = [m for m in TOKEN.finditer(text) if m.lastgroup != "comment"]
    depth = 0
    start = 0
    for index, match in enumerate(tokens):
        value = match[0]
        if match.lastgroup == "word" and value in ASM_NAMES:
            prefix = [item[0] for item in tokens[start:index]]
            suffix = [item[0] for item in tokens[index + 1:index + 5]]
            # Only a declaration's assembler label, never a global asm statement,
            # local asm, volatile asm, extended operands or a register variable.
            symbol_label = (
                depth == 0 and len([item for item in prefix if item != "__extension__"]) >= 2
                and "register" not in prefix
                and "#" not in prefix and prefix[-1] not in ("=", ",", ":")
                and len(suffix) == 4 and suffix[0] == "(" and suffix[2:] == [")", ";"]
                and SYMBOL.fullmatch(suffix[1]) is not None
            )
            if not (symbol_label or runtime_primitive(tokens, index)
                    or (depth and instruction_helper(tokens, index))
                    or (depth and unit and system_block(tokens, index, unit))
                    or (depth and fixed_register(tokens, index, unit))):
                line = text.count('\n', 0, match.start()) + 1
                problems.append(f"line {line}: inline/global assembly or "
                                "fixed-register binding is not C evidence")
        if (match.lastgroup == "word" and value == "register"
                and not (depth and fixed_register(tokens, index, unit))):
            line = text.count('\n', 0, match.start()) + 1
            problems.append(f"line {line}: a register variable is a fixed-register "
                            "binding, not C evidence")
        if value in ("__attribute__", "__attribute") and not plain_attribute(tokens, index):
            line = text.count('\n', 0, match.start()) + 1
            problems.append(f"line {line}: an attribute string that is not a plain section or "
                            "alias name, or that names the code section, is not C evidence")
        if value in ("__attribute__", "__attribute") and save_width_error(tokens, index, unit):
            line = text.count('\n', 0, match.start()) + 1
            problems.append(f"line {line}: a save width belongs to the source it was accepted for")
        if match.lastgroup != "other":
            continue
        if text[match.start():match.start() + 2] in ("<%", "%>"):
            # The compiler reads these as braces: they would hide a function body.
            line = text.count('\n', 0, match.start()) + 1
            problems.append(f"line {line}: write a brace, not its digraph")
        if value == "{":
            depth += 1
        elif value == "}":
            depth -= 1
            if depth == 0:
                start = index + 1
        elif value == ";" and depth == 0:
            start = index + 1
    return problems


def require_c_source(source: str, label: str, unit: str = "") -> None:
    """Raise when the source of UNIT holds anything but C and the reviewed statements."""
    problems = policy_errors(source, unit)
    if problems:
        raise ValueError(f"{label}: " + "; ".join(problems))
