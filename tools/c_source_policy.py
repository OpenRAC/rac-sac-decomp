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
    # Operations of the 128-bit multimedia unit: count of leading sign bits, interleave, pack.
    "EePlzcw": (False, '"plzcw %0,%1"', ('"=r"',), ('"r"',)),
    "EePextlw": (False, '"pextlw %0,%1,%2"', ('"=r"',), ('"r"', '"r"')),
    "EePpach": (False, '"ppach %0,$0,%1"', ('"=r"',), ('"r"',)),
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


def instruction_helper(tokens: list, index: int) -> str:
    """The name of the instruction helper that the asm word at TOKENS[INDEX] starts, or ""."""
    volatile = index + 1 < len(tokens) and tokens[index + 1][0] == "__volatile__"
    for name, (is_volatile, *form) in INSTRUCTION_HELPERS.items():
        if volatile == is_volatile and _fixed_statement(tokens, index + 1 + volatile, *form):
            return name
    return ""


def instruction_helpers(source: str) -> set[str]:
    """The names of the instruction helpers that SOURCE holds; empty for pure C."""
    if "asm" not in source:
        return set()
    tokens = [m for m in TOKEN.finditer(source) if m.lastgroup != "comment"]
    return {name for index, match in enumerate(tokens) if match[0] in ASM_NAMES
            for name in [instruction_helper(tokens, index)] if name}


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


def policy_errors(source: str) -> list[str]:
    """Return source-line diagnostics, ignoring comments and literal contents."""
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
                    or (depth and instruction_helper(tokens, index))):
                line = text.count('\n', 0, match.start()) + 1
                problems.append(f"line {line}: inline/global assembly or "
                                "fixed-register binding is not C evidence")
        if match.lastgroup == "word" and value == "register":
            line = text.count('\n', 0, match.start()) + 1
            problems.append(f"line {line}: a register variable is a fixed-register "
                            "binding, not C evidence")
        if value in ("__attribute__", "__attribute") and not plain_attribute(tokens, index):
            line = text.count('\n', 0, match.start()) + 1
            problems.append(f"line {line}: an attribute string that is not a plain section or "
                            "alias name, or that names the code section, is not C evidence")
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


def require_c_source(source: str, label: str) -> None:
    """Raise when a source holds anything but C and the reviewed statements."""
    problems = policy_errors(source)
    if problems:
        raise ValueError(f"{label}: " + "; ".join(problems))
