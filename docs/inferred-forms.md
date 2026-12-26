# Forms that the retail code shows only through a trace

A matching source sometimes needs a declaration or an operation that leaves no
instruction of its own in the retail code. The maintainer accepted three such
forms on 2026-12-26 (`AGENTS.md`, "Source methods of the sibling projects"),
under conditions, and this page lists every function that uses one. The source
states the form in its header.

What this page does not claim: that the original source had exactly this text.
The retail code proves the trace, not the words. The third table is the
weakest: another text could leave the same trace.

"Without it" is the best result of the source without the form, with the
compiler of the function: instruction words that agree in their place, of all
words of the function.

## Variables and objects that only the stack frame shows

The frame of the retail function holds room that no instruction uses, and
nothing else explains it.

None yet.

## Two cases or branches with one body

The compiler joined the two bodies, so the retail code holds them once. A trace
of both is left.

| Function | Bytes | Form | Trace | Without it |
| --- | ---: | --- | --- | ---: |
| `func_001551A8` | 10,260 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 2554/2565 |
| `func_00163250` | 1,508 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; two conversions to bytes stay apart | 124/377 |
| `func_00151518` | 916 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 212/229 |
| `func_00143620` | 880 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 210/220 |
| `func_001518B0` | 824 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 196/206 |
| `func_00166CF8` | 708 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the number 1 stays in a register over a call | 89/177 |
| `func_00171F20` | 512 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 105/128 |
| `func_00150D10` | 480 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 100/120 |
| `func_00152170` | 300 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 57/75 |
| `func_00162BF8` | 116 | the second result is tested although both ways return 0 | the return of 0 stands twice, once in the slot of the first branch | 28/29 |
| `func_00162C70` | 88 | the second result is tested although both ways return 0 | the return of 0 stands twice, once in the slot of the first branch | 21/22 |

## Operations without effect that the compiler removed

The last resort: a test, a copy or a calculation whose result nothing uses. It
leaves an indirect trace, such as a saved register that nothing reads or the
order of two instructions. "Forms" is the number of really different other
forms that were compiled without a match.

None yet.
