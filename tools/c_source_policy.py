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
    text = [item[0] for item in tokens[at:at + 3]]
    if text == ["(", template, ")"]:
        return not outputs and not inputs
    if text != ["(", template, ":"]:
        return False
    end = _operands_end(tokens, at + 3, outputs)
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
