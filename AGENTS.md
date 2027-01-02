# Instructions for contributors and AI agents

Read `README.md`, `docs/agents/prompt.md`, `docs/contributing/method.md`, `docs/contributing/evidence.md` and
`docs/state.md` before changing this project.

This repository adopts the **evidence standard and source layout** of the
sibling OpenRAC projects (rac1-decomp, rac2-gc-decomp, rac5-sm-decomp). It
does **not** adopt their compilers, their formats or their boundaries.

## Ten working rules

1. **Bounds and ownership.** Each replacement range has one owner, no overlaps
   or duplicate names. A compiled prefix or a next-label interval is not proof
   of a complete function. Unknown extents remain provisional and uncounted.
2. **Explicit promotion.** Count C only when the claimed body is actually
   linked at every reviewed placement and the complete-program gates pass.
   An assembly fallback preserves the baseline but earns no C credit. One
   proven zero word of linker alignment may follow a complete body, but count
   only compiled body bytes after boundary and semantic review; promote
   separately.
3. **Evidence-based profiles.** Compiler routes, options and patches require a
   measured cause, known provenance and regression controls. Do not select a
   compiler just because one sample matches. Requalify affected accepted
   bodies.
4. **Proven names and types.** Keep reference symbols stable. Descriptive
   aliases, prototypes, field sizes, offsets and signedness need evidence from
   symbols, code, callers or data. Share definitions rather than inventing
   layouts. A source is named after the function it defines, never after
   another function with the same bytes. In SNR2 modules, different named
   imports can all link to address zero before loading. Preserve the import
   name at each call relocation: equal linked bytes do not justify another
   name.
5. **Bounded experiments.** Change one hypothesis at a time. After three
   attempts with the same mismatch class, recover context, change approach or
   park the best source with its first difference and a concrete reopening
   condition.
6. **Original behavior.** Preserve original behavior, including bugs, in
   matching work. Do not add purposeless C tricks to steer code generation.
   Bug fixes and PC platform adaptations belong in explicitly separate work
   and earn no matching credit. This does not relax the limits of rule 8
   on assembly.
7. **Public hygiene.** Keep scratch directories, probes, generated lists and
   raw reports private. This includes instruction listings inside C
   comments. Index useful alternatives by function in `nonmatching/`.
   Reusable tools belong in `tools/` with tests; public text is English.
8. **Pure C evidence.** C/C++ evidence must come from compiler-generated
   instructions: no inline or global assembly, no fixed-register bindings, no
   raw instruction words, no artificial assembly barriers, and no edits to
   compiler output. A file-scope assembler-name label on a declaration is
   allowed solely to name a reference symbol; it must emit no instructions.
   Public runtime-library target primitives (GCC's original `longlong.h`
   multiplication primitive, the `__mips__` `umul_ppmm`) may be retained with
   their upstream provenance and licence, as in OpenRAC/rac1-decomp,
   OpenRAC/rac2-decomp and OpenRAC/rac5-sm-decomp; `tools/c_source_policy.py`
   accepts each reviewed primitive only in its exact upstream form, in the
   source and in its preprocessed text. A primitive is not a match: its
   compiled bytes are checked at every linked place.
   Instruction helpers are the one other exception (maintainer's decision for
   this repository, 2026-12-25, after the practice of `OpenRAC/rac3-decomp`):
   see "Instruction helpers" below.
9. **Authored form, not steered codegen.** When the compiled bytes do not
   match, the answer is the *source*, not the compiler's mood. Recover the
   authentic form of the routine: where the values live, how many are live at
   once, in which order they are produced. A construct whose only purpose is
   to move a value into a different register is not accepted.
10. **One writer in the clone.** Only the root integrates. Agents write in
    their own lot directory under `work/`.

## What counts as a match

After the applicable program layout, assembly baseline, function boundary and
compiler profile have been qualified, keep one authored C/C++ definition per
function in `src/`. A useful but nonmatching attempt belongs in
`nonmatching/`. Only a qualified toolchain reproducing the **complete retail
program bytes at every applicable placement** can establish a match.
Compiling successfully, matching a few instructions, or comparing masked bytes
cannot.

## One definition per function

The rules of `OpenRAC/rac1-decomp`, `OpenRAC/rac2-gc-decomp` and
`OpenRAC/rac3-decomp` apply here.

- A level function is the same function in every module that carries it.
  `tools/function_units.py` identifies it by its symbol, its size and its
  relocation-masked shape (an anonymous one by its shape and rank).
- Each level function has **one** source, linked at every placement in every
  module. Never keep a copy per level. A function found in several modules
  lives in `src/levels/shared/`, any other in its module's directory
  (`src/levels/frontend/`, `src/levels/01_museum/` ... `src/levels/32_credits/`).
  The file and the definition carry the function's name: its symbol, or
  `func_<tag>_<offset>` at its first placement (FE.REL first, then the levels
  by number). A symbol C refuses (the static constructors
  `_GLOBAL_$I$...cpp...`) is defined under its name with those characters
  turned into `_`, and its declaration names the symbol with
  `__asm__("<symbol>")`. A file name is cut to 120 characters (an 8-digit
  hash of the symbol ends it), so that checkouts stay under the Windows path
  limit. The `file` column of `config/levels/units.tsv` gives the name.
- A source is `<unit>.c`, or `<unit>.cc` when the function needs C++. A unit
  has one of them, never both, and a `.cc` source has a profile that names a
  `cc1plus` (`prodg2953-game-cxx`, the compiler of the game, for new sources;
  `linelabels-cxx`; `linelabels-start-cxx` for start-up functions only). A
  `.cc` source gives its function the unit's name with `extern "C"`.
  The start-up function that the compiler makes for the static objects of a
  file gets it from a label at file scope:
  `static void __static_initialization_and_destruction_0(int initialize, int priority) __asm__("<unit>");`
- The European release uses the USA source wherever its code is the same. Only a function whose code
  differs there has a second source, under `src/pal/` with the same path and name
  (`docs/setup/versions.md`, "The European release").
- Local address names carry the tag of the module they were read in
  (`func_L13_049CA0`). `docs/contributing/gates.md` explains how the gates
  resolve them at the other placements.
- Two places in one program are two functions, each with its own definition.
  This holds for the boot executable too: one file per address,
  `src/boot/func_<address>.c`, whose definition keeps a proven library name
  when it has one (newlib's `Bfree`).
- Each function is counted once, and only when its source is linked at every
  placement. Zero alignment padding is not code. `tools/function_units.py
  --check` enforces this layout and these counts.

## Source methods of the sibling projects

Check `OpenRAC/rac1-decomp` and `OpenRAC/rac2-gc-decomp` before rejecting a
source method. A method those projects accept as matching evidence is
available here, subject to the same sourcing, provenance and strict-build
checks; cite their rule in the pull request. The rulings they share:

- A nonempty `do { ... } while (0)` group around real operations is
  accepted. Dummy values, false tests, extra accesses, changed call contracts
  and empty loops that the retail code does not perform stay forbidden.
- A redundant operation that the retail code itself performs is accepted
  (maintainer's decision for this repository, 2026-12-22): a value that is
  never read, a store that is overwritten, a repeated test, an empty branch,
  two branches with the same body. Two conditions apply. The operation must
  be present in the retail instructions of that function, and the source or
  `docs/held-level-bodies.md` must say so. An operation that the retail code
  does not show, added only to steer the compiler, stays forbidden (three
  forms with a trace are accepted, see below).
- An empty loop that the retail code itself performs is accepted under the
  same two conditions (maintainer's decision for this repository,
  2026-12-24): the loop is present in the retail instructions of that
  function, and the source or `docs/held-level-bodies.md` says so. An empty
  loop that leaves no loop in the retail code, such as an empty
  `do { } while (0)`, stays forbidden.
- A read or a copy of a value that the retail code itself leaves unset is
  accepted under the same two conditions (maintainer's decision for this
  repository, 2026-12-25): the retail instructions of that function read the
  unset value, and the source or `docs/held-level-bodies.md` says so. A
  variable left unset only to steer the compiler stays forbidden.
- Three forms that the retail code shows only through a trace are accepted
  (maintainer's decision for this repository, 2026-12-26). For all three, the
  source without the form does not match with the compiler of the game, the
  header of the source says what the form is and what shows it, and
  `docs/inferred-forms.md` lists the function.
  - A variable or a small object that only the stack frame shows: the retail
    frame of that function holds its room and nothing else explains it.
  - Two cases or branches with the same body that the compiler merged: the
    retail code shows a trace of both.
  - A test, a copy or a calculation without effect that the compiler removed,
    known only by an indirect trace such as a saved register or the order of
    two instructions. This is the last resort: at least eight other forms
    were tried with the compiler of the game. An operation without any trace is
    not covered.
- One variable for several values, one after the other, is accepted
  (maintainer's decision for this repository, 2026-12-26) when the retail code
  keeps these values in one register, at least eight forms with variables of
  their own were compiled without a match, the source says so, and
  `docs/inferred-forms.md` lists the function.
- Four sources use a form of their own, each accepted for that source only (same
  date). `docs/inferred-forms.md` names them under "Single cases": `volatile` on
  a local copy, a constant in a variable of its own, a compiler option for one
  function, and an attribute for the width of a saved register. Another source
  with such a form needs a new decision.
- Declarations of one function may differ across sources when the EE ABI is
  preserved. Each register bank must keep its order, count and widths, and
  the stack arguments, the return contract and the side effects must match.
- `volatile` stays limited to hardware registers and to memory that another
  context writes, except in the one source named under "Single cases".
- Compiler routes and flags are chosen per source, with the evidence the
  profile rules require (rule 3).

## Instruction helpers

The game reaches some instructions of the R5900 that C cannot name: the
floating-point accumulator, `rsqrt.s`, the VU0 vector unit, the system
control registers, the data cache, the multimedia unit, the global pointer. Its
engine also takes the absolute value and the square
root through its own small assembly functions. A source may use a helper for
them under these conditions:

- The helper is a `static __inline__` function around one statement of the
  closed list in `tools/c_source_policy.py` (`INSTRUCTION_HELPERS`), in its
  exact text: template, constraints and `volatile`. Every source writes a
  helper in the same way. A new helper needs a review of the list, with the
  functions that show it.
- It stands for instructions that the retail code of that function holds. The
  rest of the function is C.
- `EeAbs` and `EeSqrt` hold instructions that C can also produce. They are
  accepted only where the retail code shows the helper (no code moved across
  the `abs.s`; no comparison and library call after the `sqrt.s`) and plain C
  does not match. No other ordinary instruction is accepted: no move, no
  branch, no integer operation. Two exceptions, for registers that C cannot
  name: a kernel call puts its number in `$3` and leaves its result in `$2`,
  and a library copies, stores and loads the global pointer `$gp`.
- One instruction per helper. A helper with more stands for an operation of
  several instructions (an accumulator chain, a kernel call, an exchange of
  `$gp`), or for a sequence that the retail code shows to be one statement.
- No fixed register variables, no raw words, no barrier, and no helper whose
  purpose is to move a value or to order other code. A clobber is part of the
  text in the list: it says what the instruction changes.
- Such a function is a match, but not pure C. The progress report gives the
  pure C percentage apart (category `pure_c`).
- `sceDevVu0GetCnd` and its boot copy hold their reads of the control registers
  in the function itself: the retail code gives each kind of register one
  variable, which a function of its own per read does not.

## System blocks

A closed group of routines of the console's libraries and of the movie library
holds a statement of ordinary instructions that its authors wrote as assembly.
These routines are published as C with that statement (maintainer's decision for
this repository, 2026-12-26).

- `docs/system-blocks.md` lists every routine with its evidence.
  `SYSTEM_BLOCKS` in `tools/c_source_policy.py` holds the exact texts and accepts
  each only in the source of the routines it names. A new routine needs a new
  decision of the maintainer; code of the game does not qualify.
- The vector library follows `OpenRAC/rac3-decomp`: a compiled function with one
  statement of vector or multimedia instructions is C. A statement that also
  calculates, loops or branches with ordinary instructions is not accepted.
- One routine, `func_0019CCD0`, binds one variable to a register
  (`FIXED_REGISTERS`). The rule against register variables stays for every other
  source.
- The header of the source says it, and the routine never counts as pure C.

## Original assembly

Some retail routines were written as assembly: the program entry, the exception
handlers, the save and restore of the register files, the string routines of
the SDK, and the routines of the VU0 library whose statement also calculates,
loops or branches. `config/handwritten_asm.tsv` lists them (maintainer's decision
for this repository, 2026-12-26, after the practice of
`OpenRAC/rac5-sm-decomp`).

- A row is one whole unit without a source. It names what the retail code holds
  and says whether that proves assembly (`proven`) or only points to it
  (`likely`). `tools/handwritten_asm.py` checks the table.
- Such a routine is finished work without a C source, and it never counts as C.
  The headline of the progress report counts it as finished, as the reports of
  rac1-decomp, rac2-decomp and rac3-decomp do (maintainer's decision,
  2026-12-26). The report always shows the parts as well: `c_source` (functions
  with a C source), `pure_c` and `original_asm`. Whoever quotes the headline says
  that it holds this assembly.
- No instruction listing of it is published.
- Compiled code that only holds one instruction out of reach of C does not
  belong here: write it in C with an instruction helper. A routine that gets an
  exact source leaves the table.

## Never commit

Disc images, retail executables, extracted modules, instruction listings,
disassembly, assets, proprietary tools, build output, SDK sources or headers,
leaked or NDA source, and personal paths. The `.gitignore` covers the common
local locations, but review your own diff: the guard is structural, not a
substitute for reading the diff.

## Checks

Run the repository's own checks before a commit, and describe in the pull
request what was verified and what remains provisional. Checks enforce
structural invariants, not semantic truth: names, types, patch justification,
intent and original behavior still require evidence and review.

```
python3 tools/check_repository.py
python3 -m unittest discover -s tests
python3 tools/function_units.py --check
python3 tools/gen_progress_report.py --check
python3 tools/handwritten_asm.py
python3 tools/progress.py
python3 tools/data_places.py --check
python3 tools/data_in_c.py check
python3 tools/placement_gate.py --modules <private dir> --bounds <private dir> \
                                --harness <private harness.py>
python3 tools/module_gate.py --modules <private dir> --harness <private harness.py>
```

The first eight need nothing but the repository. The last two need the
private workspace, and they are the only checks that measure a body again.
`python3 tools/data_in_c.py verify` measures the initialised data again: it
compiles each definition of `src/data/` with the values of your own disc and
compares the bytes (`docs/contributing/data-in-c.md`). Run it after a change to
`src/data/`, `include/data/` or a table of the data.
After a change to a placement table, regenerate the unit tables with
`python3 tools/function_units.py --write --modules <private dir> --boot
<private executable>`, then the report with `python3 tools/gen_progress_report.py`.

The published sources have their own build, which also checks that they are
pure C and that their objects are the ones the placement table records. With the
objects, one link of each program compares the whole game with the retail; it
finds a missing source, a wrong name and a wrong address
(`docs/contributing/gates.md`, section 4):

```
python3 tools/build.py --cpp <cpp> --cc1 <cc1> --as <as> --check --out <objects>
python3 tools/link_module.py --modules <private dir> --objects <objects> --boot <private boot>
```
