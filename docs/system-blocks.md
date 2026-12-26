# Statements of the original with ordinary instructions

A few routines of the console's libraries and of the movie library hold a
statement that their authors wrote as assembly although its instructions are
ordinary: copies of memory, waits, an empty instruction. No form in C gives that
code, because the compiler schedules, joins or allocates its own instructions
differently. The maintainer decided on 2026-12-26 that such a routine may be
published as C with the statement kept as it is, under three conditions:

- only the routines of this page, each statement in one fixed text
  (`SYSTEM_BLOCKS` in `tools/c_source_policy.py`, tied to the routine by name);
- with the evidence that the retail code shows one statement;
- never counted as pure C. The progress report leaves these routines out of the
  category `pure_c`, as it does for the instruction helpers.

Code of the game is not on this page and may not join it without a new decision.
An empty statement that only steers the compiler is not accepted anywhere.

## The vector library

For the routines that work in the vector unit or in the multimedia unit, this
repository follows `OpenRAC/rac3-decomp` (the maintainer's decision of
2026-12-26; its `AGENTS.md`, "Matching rules"): a compiled function with one
statement of such instructions is C, one statement for the whole sequence, with
real operands. The statement may also move whole quadwords in and out of the
sequence. It may not hold an ordinary calculation, a loop or a branch. A routine
whose statement has one of them stays in `config/handwritten_asm.tsv`:

- `sceVu0MulMatrix`, `sceVu0RotTransPersN` and `sceVu0ClipAll`: a loop that
  counts with a trapping addition, which rac1-decomp and rac2-decomp take as
  proof of assembly;
- `sceVu0RotTransPers`: a branch;
- `sceVu0ClipScreen` and `sceVu0ClipScreen3`: a constant built in four steps and
  a mask. With both inside the statement, `sceVu0ClipScreen` gives the exact
  code; with either of them in C, no form did.

`sceGsResetPath` and the routine that reads the system timer stay there as well:
rac3-decomp keeps its copies of both as assembly.

## The routines

"C alone" is the best result of a form without the statement: instruction words
that agree in their place, of all words of the routine.

| Routine | Bytes | Statement | Evidence in the retail code | C alone |
| --- | ---: | --- | --- | ---: |
| `sceVu0CopyVector`, `func_001797A0` | 76 | `EeCopyVector`: one quadword in and out | the copy works in `$a2` while `$v1`, `$a0` and `$a1` are free, as the first of the four copies in `sceVu0CopyMatrix` does | 16/19 |
| `sceVu0CopyMatrix`, `func_001797F0` | 100 | `EeCopyMatrix`: four quadwords in, four out | the same, in `$a2` to `$t1` | 16/25 |
| `sceVu0TransposeMatrix`, `func_001792E0` | 132 | `EeTransposeMatrix`: a transposed matrix | operations of the multimedia unit in `$t0` to `$t7` while `$v1` and `$a0` to `$a3` are free, in the order of the text | - |
| `sceVu0InversMatrix`, `func_00179368` | 172 | `EeInversMatrix`: the inverse of a placement | operations of the multimedia and the vector unit, in `$t0` to `$t7` while `$v1` and `$a0` are free | - |
| `sceVu0TransMatrix`, `func_00179720` | 124 | `EeTransMatrix`: a moved matrix | three copies in `$a3` to `$t1`, with the addition of the vector unit between the loads and the stores, while `$v1` and `$a0` are free | - |
| `sceVpu0Reset`, `func_0017A738` | 128 | `EeVu0Reset`: sets one bit of a control register of the vector units | two moves that C cannot name, with the value and the operation between them in `$t0` while lower registers are free | - |
| `sceGsResetPath_FE` | 104 | `EeVu1Reset`: the same for vector unit 1 | the register is loaded with a zero that the next instruction replaces: it is an operand of the statement | - |
| `func_00191EA0` | 376 | `EeClearContext`: clears a register context | 36 stores of `$0` in a row; the compiler of this library has no such store and goes through a register. The rest of the work then goes through `$t0` alone, in the order of the text | 46/94 |
| `func_0019B6A8` | 124 | `EeReadTimer`: reads a timer and the number of its overflows | the counter is read twice with `lwu`, which the compiler does not print for a volatile read; the work is in `$t0` to `$t2` while lower registers are free. `func_0019B658` is the same statement as a routine of its own | 13/31 |
| `func_00176358`, `func_00176368`, `func_00176378` | 12 | `EeNop`: one empty instruction | hooks for a debugger that hold nothing else; the compiler never prints a lone `nop` in front of a return | 2/3 |
| `func_001278F8`, `func_00127B28` | 560, 564 | `EeStoreQuad`, `EeStoreWordUnaligned` | no quadword store is ever moved into the slot of a branch, and the unaligned store writes the 64-bit register without the sign extension to 32 bits that the compiler puts in front of its own word stores | 130/140 |
| `func_001270B0` | 2,120 | `EeStoreQuad`, `EeLoadLong`, `EeLoadLowLong`, the halves of the unaligned loads, `EePrefetch`, `EeNopPair` | other instructions stand between the two halves of an unaligned load, which the compiler keeps together in its own loads, a load replaces the low half of a quadword, and two empty instructions put two loops on a multiple of sixteen | 76/530 |
| `func_00120250` | 6,116 | `EeLoadLongLeft`, `EeLoadLongRight`: the halves of the unaligned loads | other instructions stand between the two halves, as in `func_001270B0`. The sister project rac5-sm-decomp matches the same routine with the same two statements | 839/1529 |

`-` means that the routine also holds instructions that C cannot name, so there
is no form without a statement.

`func_00120250` is ordinary C except for that load. The plain form of the load is

```c
typedef struct Unaligned {
    unsigned long value __attribute__((packed));
} Unaligned;

static __inline__ unsigned long load_unaligned(const void *from)
{
    return ((const Unaligned *)from)->value;
}
```

It gives 6,112 bytes. With the words that moved lined up again, 1,327 of the
1,529 agree. Whoever finds a form in C that splits the load can replace the two
statements and nothing else has to change.

## One variable bound to a register

`func_0019CCD0` (500 bytes) fills the address translation table of the
processor. The retail code keeps the number of the entry, and in the last loop
the result, in `$t9` across ten calls without saving it. A compiler never does that by itself, since a call may
change `$t9`; only a variable that the source binds to the register gives it. A
plain variable gives 83 of 125 words. The maintainer accepted the bound variable
for this routine only. Every other source with a register variable is refused.
