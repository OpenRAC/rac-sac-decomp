# STATE — the anchor of the workspace

> **Convention** : this file is the resume. Read it first, update it at every
> milestone. Everything else in the private workspace is disposable; this file
> is not.

Last update: **2027-01-02** (the European release).

The European release (`SCES_554.96`, 50 Hz, twelve languages) is done in the same way as the USA one.
One link of each of its 32 programs gives the file of the disc, and the disc image with the rebuilt
files has its pinned hash (`tools/link_module.py --version pal`, `docs/contributing/gates.md`). Its
report counts 26,294 functions and 8,149,736 bytes.

- **The same code.** 315,501 of the 329,296 places of the modules and 3,287 of the 3,290 functions of
  the boot executable are the USA code at another address. They use the USA source
  (`tools/carry.py`, `config/versions/pal/`).
- **Other code.** 2,722 functions have a source of their own under `src/pal/`. Most differ in numbers
  only: steps of 1/25 and 1/50 second, waits counted in pictures, numbers of texts, and a drawing
  manager with room for 50 more flat objects. 43 more use the USA source: 30 hold the size
  of their program as a number, the 12 of zlib are compiled with `-O2` instead of `-Os`, and one stands in
  one more level.
- **Only in Europe.** The screen that chooses the language (`SCRN_CHOOSELANG_...`), with the calls
  from the menus and the pause, and `HEROSKIN_GetSkinID`. The film request limits the language, and the
  save date is written with the day first.
- **Behaviour that is not only the picture rate.** Many springs take the longer step but keep the decay
  for 30 or 60 pictures, so they move a little differently. The headers of these sources say so.

One European function needs a form that only a trace shows (`docs/inferred-forms.md`).

**The initialised data of the European release.** Every counted byte of its 32 programs has a definition and a label, too: 16,840,892 of 16,840,892 bytes are equal
(`tools/data_in_c.py verify`), beside the 16,833,468 of the USA release. Both releases share one catalogue of 14,822 definitions: 14,800 objects are in both and keep the USA label, name,
type and definition, 18 are only in Europe (13 of them have a name, the other five are zeros at the end of a module), and 4 blocks of alignment are only in the USA release.
The European tables are `config/versions/pal/{levels,boot}/data_blocks.tsv`; the USA tables did not change. `docs/contributing/data-in-c.md` says what differs.

Last update before: **2027-01-01** (the initialised data of the NTSC-U release in C).

Each object of the initialised data has a definition in C under `src/data/`, without its values:
14,804 definitions for 177,987 places in the 31 modules and the boot executable, and
680 records in `include/data/`. `tools/data_in_c.py verify` takes the values from your own disc,
compiles every definition with the compiler of the game and compares the result: all
16,833,468 bytes are equal. `docs/contributing/data-in-c.md` has the commands and what this proves.
The report counts data apart from code, so the figures of the code are as before.

2,814 names are symbols of the disc and 11,489 describe what the code does with the object.

**What is not done.** 501 objects have only a label. 380 records have fields whose use is not
proved. The program gates still take their data from the disc, and the European release has no
tables of its data.

Last update before: **2026-12-26** (the headline counts original assembly as finished).

The headline of the progress report follows rac1-decomp, rac2-decomp and
rac3-decomp (the maintainer's decision): it counts the functions with a C source
and the original assembly of `config/handwritten_asm.tsv`. That is all of the
8,145,496 bytes and 26,282 functions. No code changed. The parts, as categories
of the report:

- `c_source`, functions with a C source: 26,225 functions, 99.80% of the code;
- `pure_c`, sources without an instruction helper or a system block: 92.06%;
- `original_asm`: 57 functions and one fragment, 16,024 bytes, 0.20%.

Entries below this one count without the original assembly in their headline.

Last update before: **2026-12-26** (three routines of the vector library).

`sceVu0TransposeMatrix`, `sceVu0InversMatrix` and `sceVu0TransMatrix`, with their
boot copies, leave the table of original assembly and are C with one statement.
The rule is the one of `OpenRAC/rac3-decomp`: a compiled function round one
statement of vector instructions is C; a statement that also calculates, loops
or branches with ordinary instructions is not. `docs/system-blocks.md` says why
six routines of the same library, and their copies, stay assembly.

The tables report 22,935/22,951 level functions (7,498,340 of 7,501,608 bytes)
and 3,290/3,331 boot functions (631,132 of 643,888 bytes): 99.80% of the code. The
other 57 functions are original assembly, which no C source gives.

Last update before: **2026-12-26** (one link of each program).

`tools/link_module.py` gives all the objects of a program to one linker run. The
31 modules and the boot executable come out with their pinned hashes, and so
does the disc image that carries them. A function has the address that the link
gives to its source, and the relocations, imports and exports of the modules are
those of the linked objects. `docs/contributing/gates.md`, section 4, has the
run, the origin of every byte and what the gate takes from the retail.

**The 15 names are clear.** Short functions with the same code had one name for
several copies. The code of their callers shows which copy is which:
`config/levels/unit_copies.tsv` holds 559 placements that follow from it. About
600 old names in the callers, of the levels and of the boot executable, are now
the name that the source defines, and 29 library functions of the boot
executable have their real name. In every program each name has one address.

The tables report 22,932/22,951 level functions (7,497,912 of 7,501,608 bytes)
and 3,287/3,331 boot functions (630,704 of 643,888 bytes): five more functions,
because some copies are functions of the front end alone. The percentages stay
at 99.79%, 92.06% without the sources that use an instruction helper, and
100.00% with the original assembly routines.

**What is not done.** Better names and types for functions, data and fields; the
sources that use an instruction helper or a statement of the original (7.73% of
the code). The data of the game stays on the user's disc (`LEGAL.md`).

Last update before: **2026-12-26** (the gate over the whole game).

The sources rebuild the code of the 31 modules. Every module, and the disc image
that carries them, has its pinned hash; `docs/contributing/gates.md`, section 4,
has the run and what it does not prove: the data, one link of all the objects of
a module, and 15 names.

The run compared the address of every name over all the sources of a module. Ten
sources had correct code with a wrong name for a variable or a function; they
are corrected and proved again. 368 object hashes came from another way to
compile the same code and now follow `tools/build.py --check`, which passes for
all 26,214 sources.

**A name can change the code.** The order in which the compiler moves addresses
out of a loop depends on their names. In `SCRNSKINSCREEN_Init__Fv` the right
address names give another order than the retail code, and two of them stood
exchanged in the source. With the descriptive name `hideSkinMoby_L01_264FB0`
both the code and the addresses are right.

Last update before: **2026-12-26** (the hard cases: 18 more level functions, 22
more boot functions).

The tables report 22,927/22,946 level functions (7,497,680 of 7,501,376 bytes)
and 3,287/3,331 boot functions (630,704 of 643,888 bytes); the report gives
99.79% of the code, from 99.34%, and 92.06% without the sources that use an
instruction helper. With the original assembly routines 100.00% is finished.

**No function is open.** Each of the 26,277 candidate functions has a C source
that is exact at every placement, or a row in `config/handwritten_asm.tsv` as
original assembly (64 rows, 53 of them proven and 11 likely). What is not done:
the data of the program, one link of all the objects of a module
(`docs/contributing/gates.md`, section 4); better names for
functions, data and fields; and 7.73% of the code whose sources use at least one
instruction helper or one statement of the original.

**Statements of the original.** 17 library routines keep one statement of
ordinary instructions, each tied to its routine by name in
`tools/c_source_policy.py`. `docs/system-blocks.md` has the evidence. They never
count as pure C.

**Forms accepted one by one.** One variable for several values is accepted where
the retail code has them in one register, and four sources use a form that is
accepted for them alone: `docs/inferred-forms.md`. The attribute in
`Render__11ApeInstance` is the weakest of them: it reproduces the code, but what
caused that code is not known. `docs/held-level-bodies.md` is empty now.

**Registers that a removed check explains.** When one value stands in a higher
register than any plain form gives, a check behind it often explains it: the
compiler deletes the check only after it has given out the registers, so the
values of the check still pushed the others up. `docs/inferred-forms.md` has 215
functions now.

Last update before: **2026-12-26** (the last large batch before the hard cases;
161 more level functions, 7 more boot functions, a public source for thirteen
original assembly routines).

The tables report 22,909/22,946 level functions (7,477,888 of 7,501,376 bytes)
and 3,265/3,331 boot functions (613,216 of 643,888 bytes); the report gives
99.34% of the code, from 96.99%, and 91.82% without the sources that use an
instruction helper. With the original assembly routines 99.54% is finished.

**The string routines have a public source.** The memory and string functions
of the boot program are the EE versions of newlib. Their files in
`newlib/libc/machine/r5900` of `SSXModding/ps2-ee-toolchain`, the source of the
EE toolchain, assemble to the retail bytes, all thirteen, so
`config/handwritten_asm.tsv` calls them proven. The C
part of the same library is the first place to look for a library function:
`__sflags` follows its text.

**What an unread test leaves.** A test of two conditions whose answer nothing
reads disappears with its loads and constants, but it leaves the end of a block
and the registers that its values held. Where a constant or a copy stands in
front of its place, or two saved registers are swapped, a range check without a
reader is a candidate. `docs/inferred-forms.md` has 191 functions now.

Last update before: **2026-12-26** (sources with one of the three accepted
forms; 98 more level functions).

The tables report 22,748/22,945 level functions (7,294,968 of 7,501,164 bytes)
and 3,258/3,331 boot functions (605,016 of 643,888 bytes); the report gives
96.99% of the code, from 95.56%, and 89.84% without the sources that use an
instruction helper. With the original assembly routines 97.18% is finished.

**The frame of the searches in the moving grids.** Many collision functions
have 4 to 16 bytes in their frame that no instruction uses. They come from an
object without data whose empty destructor is inline: the search of the two
grids is a member of it. A new source of that family should start with it.

**Forms known by a trace.** `docs/inferred-forms.md` has 107 functions now.

Last update before: **2026-12-26** (three accepted forms with a public list, a
table of the original assembly routines; 13 more level functions, 11 more
boot functions).

The tables report 22,650/22,945 level functions (7,178,496 of 7,501,164 bytes)
and 3,258/3,331 boot functions (605,016 of 643,888 bytes); the report gives
95.56% of the code, from 95.14%, and 89.22% without the sources that use an
instruction helper. With the original assembly routines, which never count as
matched, 95.75% of the code is finished.

**Forms known by a trace.** The maintainer accepted three forms that leave no
instruction of their own: room in the stack frame, two cases with one body, and
an operation that the compiler removed. `AGENTS.md` has the conditions and
`docs/inferred-forms.md` lists each function with its trace and the best result
without the form (11 functions so far).

**Original assembly.** `config/handwritten_asm.tsv` lists 58 routines
(15,624 bytes) that were written as assembly, with what the retail code shows for
each. The report shows them in categories of their own.

**The sound library is C++.** Its large functions match with the C++ compiler
of the SDK and the assembler of the pinned toolchain.

Last update before: **2026-12-26** (Sony's vector library and constructors of the engine;
49 more level functions, 24 more boot functions).

The tables report 22,637/22,945 level functions (7,160,916 of 7,501,164 bytes)
and 3,247/3,331 boot functions (588,424 of 643,888 bytes); the report gives
95.14% of the code, from 94.88%, and 88.88% without the sources that use an
instruction helper.

**Sequences of the vector unit.** Most routines of Sony's VU0 library are one
assembly statement in a C function. The closed list has these statements now
(`VU0_SEQUENCES` in `tools/c_source_policy.py`): they hold instructions of the
vector unit only, with the `mfc1` or `mtc1` that moves a float into or out of
it, and a test checks that. The routines whose statement also holds ordinary
instructions (matrix product, rotations, clipping, copies) are not among them.

**Engine code is C++.** `BlendInNode` and `GetConstrainer` stayed a few words
off in C and were exact at once as C++ classes with their real bases.

Last update before: **2026-12-26** (the compiler of the game; 120 more level functions,
9 more boot functions).

The tables report 22,588/22,945 level functions (7,142,636 of 7,501,164 bytes)
and 3,223/3,331 boot functions (585,528 of 643,888 bytes); the report gives
94.88% of the code, from 93.19%, and 88.69% without the sources that use an
instruction helper.

**The compiler of the game.** The unmodified compilers of SN ProDG 3.01, the C
and the C++ one, give the retail code of the engine and of the levels with
`-O2 -G0 -fopt-stack -gstabs` and the vector registers `vf0` to `vf15`. No
patch is needed: functions that no patched GNU compiler matched are exact at
the first try, among them C++ classes, vector code and `inflate_table` (with
`-Os`). The profiles are `prodg2953-game` and `prodg2953-game-cxx`. The older
profiles stay: the published sources are proved with them. New level sources
should start with these two.

Two habits of the original show with it. The square root goes through a small
inline function of its own, whose line label makes the two empty instructions
before `sqrt.s`; and 64-bit values are `long`, because `long long` has 128 bits
in this compiler.

Every new source went through one review by another reader, and every
correction was proved again. Sources that match but need a form that is not
accepted are in `docs/held-level-bodies.md`.

Last update before: **2026-12-26** (the bounds of the level functions).

The tables report 22,468/22,945 level functions (7,010,304 of 7,501,164 bytes);
the report gives 93.19% of the code, from 93.14%. No source was added: the
total is smaller because pieces that were counted several times are now one
function that several modules share.

`tools/level_bounds.py` applies the rule of the boot executable to the 31
modules: the relocated calls and jumps, the exported symbols, the pointers, the
addresses that the code builds, and the control flow say where a function
begins, and whether it goes on after a return. A proved body keeps its unit;
some published units still hold more than one function of the game, which is a
task of its own.

`_dll_text_end` is not a function. It is a symbol of the linker, and its value
is the size of the code counted from the first function. In 8 modules the last
functions lie after the last jump, so the code interval was 128 bytes short;
`tools/code_intervals.py` now uses that symbol too, and the intervals hold
69,484,544 bytes.

Last update before: **2026-12-26** (193 more level functions, 21 more boot functions,
and four static initialisers in C++).

The tables report 22,468/22,925 level functions (7,010,304 of 7,505,896 bytes)
and 3,214/3,331 boot functions (580,228 of 643,888 bytes); the report gives
93.14% of the code, from 87.89%, and 87.37% without the sources that use an
instruction helper.

**The static initialisers.** The largest functions of the levels, 28 KB each,
are the initialisers of C++ files with static objects. They are written as
such files and compiled with `linelabels-start-cxx`; `tools/startup_object.py`
compares the initialiser, its constructors and the zero-filled objects.

**Names of unnamed data.** The compiler orders some address loads by the name
of the object. Data without a symbol has a name of ours, which describes it and
carries its address; where the order depends on it, the header says so.

**The constructor of the draw manager** matches with the compiler of the video
library and `-fopt-stack`, in all 15 forms.

Every new source went through one review by another reader, and every
correction was proved again. Sources that match but need a form that is not
accepted are in `docs/held-level-bodies.md`.

Last update before: **2026-12-25** (210 more level functions, 34 more boot functions,
and the vector unit).

The tables report 22,275/22,925 level functions (6,589,804 of 7,505,896 bytes)
and 3,193/3,331 boot functions (573,348 of 643,888 bytes); the report gives
87.89% of the code, from 86.11%, and 83.59% without the sources that use an
instruction helper.

**The vector unit.** The retail code puts one VU0 instruction at a time between
ordinary ones, on registers that the compiler chose. `linelabels-vu` is
`linelabels` with the 32 vector registers as a class that only an asm operand
can ask for (`docs/toolchains/linelabels-vu.patch`). The 1,515 sources accepted
on `linelabels` give the same code with it. The helpers for single vector
operations are in the closed list. This ends the class "The vector bodies are
not reproducible in pure C" below: they are matches, but not pure C.

The library units that show `min.s` and `max.s`, or `rsqrt.s` without a helper,
were compiled with `-ffast-math`; plain C gives these instructions with it, so
those units stay pure C.

`sdk991111-cxx` compiles four C++ units of the exception runtime of the boot.
The proof covers their code and addresses; the exception tables and the frame
records of the objects are not compared.

Every new source went through an
independent review, a correction with a new proof, and a check of the
corrections. Eight sources that match were taken back out by it and are in
`docs/held-level-bodies.md`. The review also found external names that are not
symbols of the game; every external name of a new source now exists in the
symbol tables of the modules or carries its address.

Last update before: **2026-12-25** (143 more level functions, 62 more boot functions,
and five compiler routes).

The tables report 22,065/22,925 level functions (6,453,468 of 7,505,896 bytes)
and 3,159/3,331 boot functions (564,508 of 643,888 bytes); the report gives
86.11% of the code, from 83.49%, and 83.10% without the sources that use an
instruction helper.

The boot functions that waited for a compiler with the frame of
`boot-frame-down` and the nops of `linelabels` have one:
`docs/toolchains/linelabels-boot-frame.patch`. The other four routes pair a
compiler and an assembler that other routes already use. Two groups of the boot
have a clear pair now: the sound library matches with `prodg2952+ee-sdk-as`,
the video library with the `rac5-prodg2953` routes and `-fopt-stack`.

Two functions of the video library (`func_00124B40`, `func_00129478`) need the
code that the compiler makes with debug information. They are built with
`-gcoff`, which puts no path in the object.

Four more instruction helpers are in the list: a data cache operation, the
cache tag, the status of the vector units, and the store of `$gp` that a
library keeps for its callbacks.

Last update before: **2026-12-25** (181 more level functions, 184 more boot
functions, and instruction helpers).

The tables report 21,922/22,925 level functions (6,296,856 of 7,505,896 bytes)
and 3,097/3,331 boot functions (507,300 of 643,888 bytes); the report gives
83.49% of the code, from 81.66%. No new compiler route is needed.

**Instruction helpers.** The maintainer accepts small assembly helpers for the
instructions that C cannot name, and for the absolute value and the square root
of the engine's own math library (AGENTS.md, "Instruction helpers"). The list
is closed: `tools/c_source_policy.py` holds the exact text of each. A function
whose source uses one is a match but not pure C, and the report counts it apart:
the category `pure_c` gives 82.08%. The helpers opened the solid and textured
drawing functions of the HUD, whose fast sine takes its absolute value through
`EeAbs`, and the kernel calls of the boot. This lifts the rule that closed the
class "The vector bodies are not reproducible in pure C" below: the helpers for
the vector unit are still to be written and reviewed.

Last update before: **2026-12-24** (2,388 more level functions and 372 more boot
functions).

The tables report 21,741/22,925 level functions (6,154,336 of 7,505,896 bytes)
and 2,913/3,331 boot functions (501,172 of 643,888 bytes); the report gives
81.66% of the code, from 72.49%. No new compiler route is needed.

The two boot bodies that were only the end of a longer function are gone:
`func_00131F38` and `func_00144498` are now proved whole, in place of
`func_00132000` and `func_001444AC`. The boot holds 3,331 functions.

Ten accepted boot definitions are corrected. Seven ignored an argument that a
caller passes or gave it another type, two returned 32 bits of a 64-bit result
and one returned 64 bits for an `int`. Their bytes do not change.

`docs/held-level-bodies.md` lists the 109 level and 16 boot functions that
match but are held back, with the reason for each. Of the functions still open,
several hundred use instructions that no C form of the compilers here gives
(`vu0` macro instructions, multimedia instructions, system calls and the `$gp`
register). About 40 boot functions have finished C and wait for a small
difference of the compiler: hazard nops before `div.s` together with the frame
of `boot-frame-down`, and divisions in branch delay slots.

Last update before: **2026-12-24** (1,923 more level functions, 1,669 more boot
functions, and real bounds for the boot functions).

The tables report 19,353/22,925 level functions (5,486,828 bytes) and
2,543/3,333 boot functions (420,832 of 643,888 bytes); the report gives 72.49%
of the code, from 53.42%. Many level sources are per-module variants of one
function, and the tables count each body. The compiler routes added here are
in `config/toolchain.json`, their patches in `docs/toolchains/`.

C++ sources are accepted beside the C ones; the level directories hold 9.

173 accepted level definitions are corrected: most were `void` although the
retail callers read their result. Three with the same fault are not:
`LevelUpBolt_RegisterSystem` and two variants of
`RatchetShipExhaust_RegisterParticleSystem`. About 3,000 other level
definitions have other parameters than their symbol, nearly all of them fewer;
about 1,600 have an empty body. They are exact and are not changed here.

The boot table cut functions wherever a data word looked like a code address:
at every label of a `switch`, at the rows of the exception table, and at plain
numbers in tables of constants. `tools/boot_bounds.py` now reads the control
flow. Direct call targets, the entry point and the 3,045 code symbols that the
boot exports to the modules always start a function. Any other address is
joined to the function before it when a branch, a jump table or an exception
row spans it, when it is a delay slot, or when the code before it runs on into
it. In the other direction, code after a return that nothing connects with the
code before it is a function of its own (`func_00191A60` is one), so a joined function does not swallow its neighbour.

100 functions are now whole that were 652 units before. The boot holds 3,333
functions instead of 3,819; every accepted body keeps its unit, and .text is
still 650,932 bytes. The candidate code goes from 644,004 to 643,888 bytes:
alignment between functions that shared a unit now counts as padding.

Two accepted boot bodies were the last eight bytes of a longer function, not
functions; the update above replaces them.

Last update before: **2026-12-23** (163 functions ported from rac5-sm-decomp).

163 level sources are added. The tables report 17,430/22,925 level functions
(4,281,828 bytes) and, unchanged, 874/3,819 boot functions; the report gives
53.42% of the code, from 52.60%. Every source was compiled and linked at every
one of its placements.

**The two games share code, and the sibling project had already matched it.** A
comparison of the open functions with the matched ones of
`OpenRAC/rac5-sm-decomp`, with relocations masked, found 187 candidates: 71
with the same instructions and 116 that differ only in constants or field
offsets. The second group needs this game's own structure layouts: the
collision mesh has one more word before its cell counts, the player and moby
fields moved, and some limits are two or four times larger. Each source names
the file it comes from.

Five of them were in `docs/held-level-bodies.md` for a redundant operation that
the retail code performs; the source now says so. Seven records of
`nonmatching/levels/` are removed because their function is now proved.

Candidates left out: `COL_FindClosestFloorTriangle__FRC4VEC3Pf` and
`func_L01_02BE88` match only with a loop that runs once, added to steer the
compiler; `__register_frame_info_table` still waits for the decision on its
origin; nine have a C++ source; the others do not match with a route of this
project or need a larger change.

Last update before: **2026-12-22** (45 compiler labels corrected, and the ruling on
redundant operations).

45 sources of the last lot named the wrong compiler route: 33 `loopalign` and
12 `wideargs`. None of them is exact with the route it named. All are exact
with `linelabels`, whose object is the one the table records, so only the
`profile` column changes. The check was an independent rebuild of the
`linelabels` tools from `docs/toolchains/linelabels.patch`, at one placement
per source.

The maintainer accepted redundant operations that the retail code itself
performs; the rule and its two conditions are in `AGENTS.md`. The held back
functions that need only this can now be proposed.

Last update before: **2026-12-22** (4,497 more level functions, and two
compiler routes).

4,497 level sources are added. The tables report 17,267/22,925 level functions
(4,215,644 bytes) and, unchanged, 874/3,819 boot functions; the report gives
52.60% of the code, from 24.15%. Every source was compiled and linked at every
one of its placements. 242 records of `nonmatching/levels/` are removed because
their function is now proved. Many of the sources are per-module variants of
one function, and the tables count each body.

**Two routes are added, `linelabels` and `linelabels-init`.** The pinned tree has
passes that the retail compiler lacks, most of them added by Cygnus in 1998 and
1999, and the retail objects carry the line and block labels of a `-g`
compilation, which stop the assembler and the delay slot pass from moving
instructions. With those differences removed, one compiler reproduces 16,870 of
the 17,267 level sources at `-O2 -G0`; the pinned one reproduces 14,763. zlib is
the independent check, because its source is public: `inflate`, `inflate_fast`
and `crc32` are exact at `-Os` with this compiler, and not with the pinned one. 540 sources of this lot
use the two routes; the others keep the route they were proved on. The patches
are in `docs/toolchains/`, the measurements in `config/toolchain.json`.

**245 matching functions (391,628 bytes) are held back** and listed in
`docs/held-level-bodies.md`. Nearly all of them match only with an unread or
overwritten value, a repeated test or two equal branches that the retail code
itself contains. Six are static initialisers (160,848 bytes): five need a counter
that nothing reads, one writes to an object declared const.

`tools/check_repository.py` allows `config/levels/body_sources.tsv` up to 8 MiB:
the table has one row per source and passed the 4 MiB limit. Thirteen source
hashes in the two source tables were out of date after comment changes, two of
them before this lot; they are corrected. No object hash changed.

Last update before: **2026-12-22** (correction of the published figures, and the
vendor screen).

**The figures of the fifth lot were too high.** The placement table still held
the rows of 28 sources that were not in the repository: 20 withdrawn or held
back, and the 8 variants of `SCRNVENDOR_Render`. The report gave 24.90%; the
repository then held 23.73% (1,934,372 bytes). The rows are removed, and
`tools/function_units.py --check` now fails when a placement names a source
that does not exist.

`SCRNVENDOR_Render` (8 variants, 33,616 bytes, 30 placements) is added with the
maintainer's agreement: twice, the two branches of a test have the same body,
as in the retail code. The tables now report 12,770/22,925 level functions
(1,896,488 bytes) and 874/3,819 boot functions; the report gives 24.15%.

Last update before: **2026-12-22** (fifth lot, close of the campaign).

252 sources are added: the start-up function of 30 level modules, the particle
system set-up, 79 small functions with a `switch`, particle emitters and the
enemy vehicles. This lot first published 12,790 level functions and
24.90% of the code; those figures were wrong and are corrected above. Many
of the sources are variants of one function that differ by module, and the
tables count each body. Every source was compiled and linked at every one of
its placements; the full disc was not recomposed.

**Eight sources of an earlier lot are withdrawn** (the `EmitParticles` variants
of `DRIPPYFIRE_ConeEmitter`): they matched, but set a vector to zero and then
overwrote it before any read, a form the project does not accept. Matching
bodies that need such a form, a repeated test or two identical branches are
held back until the maintainer decides.

Points a reader may question: the target of a C++ `new` is computed before the
allocation with a comma expression in the start-up functions; `MaterialRef` in
`ConvertMaterial` is a structure of one pointer; the default case of
`func_L01_099020` stores to address 0, as the retail code does.

Last update before: **2026-12-22** (whole switch functions, and the first static
initialisers).

**The inventory cut functions at the labels of their jump tables.** Every code
pointer in the data used to start a candidate, and the entries of a `switch`
jump table are code pointers, so a function with a jump table was counted as
several pieces that no C source could match. `tools/function_inventory.py` now
recognises a table by the code that reads it (bound, relocated table address,
indirect jump) and by its entries (all relocated, all inside the function that
jumps). Consequences on the published numbers:

- 25,377 level candidates become 22,925 whole functions;
- 77 sources of 8 or 12 bytes that only covered the tail of a case, or a
  duplicate of another function, were removed: they were not functions;
- the code total grows from 8,002,736 to 8,149,900 bytes, because pieces that
  several modules shared are now part of functions that differ by module. The
  percentage is lower for the same work.

A body with a jump table is accepted only when the table itself, linked at the
address the code reads, equals the retail bytes.

This lot adds 63 sources: smoke trail, screen flash, dripping fire and spark
emitters, two switch functions, and three static initialisers of 10 to 23 KB.
The tables now report 12,518/22,925 level functions (1,557,236 bytes) and
874/3,819 boot functions; the report gives 19.98% of the code. The compiler
route `retail4-init` was added for the static initialisers: it is neutral on
the control over the proved sources. Every source was compiled and linked at
every one of its placements; the full disc was not recomposed for this lot.

Last update before: **2026-12-21** (the third per-level variants lot).

The third variants lot proves 468 level function units: the two-dimensional
mesh readers, the HUD animations, the particle emitters and their inlined
update functions, the moby draw helpers.  Most are again variants of the same
functions, one body per module, and each body counts as its own unit.  The
tables now report 12,532/25,377 level functions (1,377,116 bytes) and
874/3,819 boot functions; the report gives 18.10% of the code.

Two compiler routes were added to `config/toolchain.json`: `retail4` (memset
arguments, class aggregates, invariant motion threshold, variadic saves, and
labels in front of the hazard nops) gains 6 bodies and loses 7 on the control
over the 12,064 sources proved before this lot; `retail4-div` (padding of the
divisions decided before the second scheduling pass) gains 42 and loses 28.
Neither replaces the other routes: each is used only for the bodies that need
it.

Every source was compiled and linked at every one of its placements. The full
disc was not recomposed for this lot.

Last update before: **2026-12-21** (the second per-level variants lot).

The second variants lot proves 143 level function units: the remaining draw
manager bodies, the front end and level start functions, the rocket and smoke
ring emitters, the rectangle dust emitter. As in the first lot many of them are
variants of the same functions, one body per module. The tables now report
12,064/25,377 level functions (1,003,360 bytes) and 874/3,819 boot functions;
the report gives 13.43% of the code.

Two compiler routes were added to `config/toolchain.json`, each with its
regression control over the proved sources: `loopalign` (length of block moves
in the padding of short loops, and no nop between a `mtc1` and an aligned loop
head) gains 31 bodies and loses none; `loopalign-div` adds three padding rules
for the divisions, gains 54 and loses 10, so it is used only where it is
needed.

Every source was compiled and linked at every one of its placements. The full
disc was not recomposed for this lot.

Last update before: **2026-12-21** (the per-level variants lot).

The variants lot proves 450 level function units. Most of them are *variants*:
the draw manager's pools have a different size in most modules, so the same
function exists in up to eleven bodies that differ only by offsets, array
sizes and data addresses. The unit tables count each body as its own unit, and
so does the report: these units come from about fifty distinct functions, not
from 450. The tables now report 11,921/25,377 level functions (838,560 bytes)
and 874/3,819 boot functions; the report gives 11.37% of the code.

Three things were learned:

- the manager pointer is a C++ static member: declared as a struct member it
  is read again after every store, as the retail does;
- the functions that receive stack arguments save their registers in 16-byte
  slots. A new compiler route (`config/toolchain.json`, id `wideargs`) models
  it; its regression control is recorded there. It proves its first 22 units,
  two 2D mesh readers in eleven variants each;
- `DRAW_DrawRing` keeps a texture coordinate written twice, as the retail does.
  The maintainer accepted that form for this function; its sources say so.

Every source was compiled and linked at every one of its placements. The full
disc was not recomposed for this lot.

Earlier: **2026-12-21** (the cross-game twin lot).

The cross-game twin lot proves 4 level function units at 75 placements,
covering 7,388 bytes by placement. Each unit is an open function whose
relocation-masked body equals the body of a proved function of the sibling
project `rac5-sm-decomp` (GPL); the port keeps the retail symbol, the retail
callee and the retail globals, and its header cites the upstream file. The
unit tables now report 11,471/25,377 level functions (676,856 bytes) and,
unchanged, 866/3,819 boot functions. Every source was recompiled and
linked again at every placement, the affected modules are identical to the
retail ones, and the recomposed USA disc hashes to the pinned value.

Thirteen attempts are retained in `nonmatching/levels/` with their first
difference: the ports keep the order of the data references of the donor,
and the retail bodies differ there. Eight further candidates have a donor
that includes a header, and four candidates are not retail functions (one
is the tail of another function, three do not return).

Last update before: **2026-12-21** (the internal twin lot).

The twin lot proves 42 level function units at 464 placements, covering
24,268 bytes by placement, in all 31 modules. Each unit is an open function
whose relocation-masked body equals the body of an already proved function
of this repository; the port keeps the retail symbol, the retail callee and
the retail globals, and its header cites the source it was ported from. The
unit tables now report 11,467/25,377 level functions (676,404 bytes) and,
unchanged, 866/3,819 boot functions. Every source was recompiled and
linked again at every placement, the 31 rebuilt modules are identical to
the retail ones, and the recomposed USA disc hashes to the pinned
`128abfa2fb8eb4dc253513d3beb9029dfb8698966ecc7b8266230e8739b8e908`. One
attempt is retained in `nonmatching/levels/`: the body of
`RATCHET_UpdateDeathCamera__FP6PLAYER` carries one more local data
reference than the donor's source can name, and its five placements stay
open until that reference is named in every module.

Last update before: **2026-12-18** (the twins, near-twin and authored-wave branch).

The branch `match/rac5-twins-and-wave1` adds 2,144 level function units
at 40,443 placements, covering 6,078,236 bytes by placement in all 31
modules. The unit tables now report 11,425/25,377 level functions
(670,188 bytes) and, unchanged, 866/3,819 boot functions. These bodies
are proved, not promoted: the complete-program gate does not exist yet.
The sources are 85 rac5-sm-decomp twins and 88 near-twin ports, which
cite their upstream files, and authored sources from ten waves of lots.
Each source was linked again at every placement before integration and
read against `AGENTS.md` by a second reviewer. A later audit read every
source of the branch again: 297 were repaired (code forms, names and
types, comments) and proved again at every placement with unchanged
objects, and 99 that link only through a construct the rules refuse were
moved to `nonmatching/levels/`. Profiles: 1,836 `gnu-ee-20261015`, 144
`divpad`, 83 `rac5-gnu-ee-trial`, 73 `sdk991111` and 8
`rac5-pinned-mfc1`, whose recorded scope now also covers authored
sources (`config/toolchain.json`, for review); no new route.

The pinned replay reproduced the 2,144 submitted object hashes. Two SDK
objects, `sn_reg_frame` and `sn_dereg_frame`, originally had eight-byte
section alignment. The SN linker moved their FE entries four bytes past
0x0D7D74 and 0x0D7D8C. The recorded `-malign-functions=2` flag requests
four-byte alignment for both across all modules. Only their object hashes
and flags change.

Regenerate private bounds with `tools/function_inventory.py` before
replaying the placement gate. Six exports per module end in calls to
`abort` or direct tail jumps. Their bounds require the expected transfer
and relocation target, the delay slot, and at most one zero padding word.
The 186 new bounds agree with the table. For the four placements of
`GadgetBot_TeleportBots__FPC7MATRIX4bT1_L04.c`, resolve the bot stack
base by subtracting the object's field addend from the relocated address.
The base and its field at +12 must resolve to the same symbol.

The branch retains 419 attempts in `nonmatching/levels/`, each with its
profile, its first difference or refused construct, and a reopening
condition. 105 of them link exactly, but only through a construct the
rules refuse (99 are the sources the audit moved out of `src/`).
Twenty-one link exactly only under a rac5-sm-decomp build variant this
project has not qualified: `gnu-ee-trial-divpad-blockmove` for the eight
`GCS_Wave*Grid_LoadWave` functions and `IKLEG_Init`, the `span5` and
`span5b` assemblers, and `sdk991111sync`, which is the composition of
`rac5-sdk991111sync` outside its recorded scope (section 6). The rest are
near misses. Thirty-one candidate units look wrongly bounded: thirty read
their inputs from the saved registers of an enclosing function and have
no standalone body, and `ForAllChildren__6ApeObjPFR6ApeObjPv_bPvb` spans
two functions. About 760 further units keep private attempts that are too
far from the retail bytes to be useful; most differ first in the stack
frame or the saved registers, then in register allocation and instruction
order.

Eight fixed-size IFF read overloads, the underlying byte reader and the
RAM file's seek function now match in the USA release. The placement gate
checks all 310 addresses, covering 10,168 bytes. The assembly-baseline
module gate reproduced all 31 modules and the pinned disc hash. The
chunk ID and size accessors and the reader's open method are retained in
`nonmatching/levels/` with their first differing bytes.

The same December campaign proves 76 free-list specializations and 13
unsigned map comparators. These 89 C sources cover 2,759 placements and
125,984 bytes by placement. All placements were linked independently.
The resulting 31 modules and the USA disc reproduce the pinned hashes.

The next group adds 33 constructors, nine destructors, 22 array append
methods and 13 map sort methods. The 77 sources reproduce 1,717 placements
and 133,036 bytes by placement. The 31 rebuilt modules and the USA disc
match their references. Two constructor attempts are retained in
`nonmatching/levels/`.

Another 102 functions cover array deletion, map insertion, base
destructors, field updates and forwarding methods. The gate links 2,013
placements and covers 129,068 bytes by placement. All affected modules
and the USA disc match their reference hashes. Seven more attempts are
retained in `nonmatching/levels/`, including alternatives to earlier
attempts.

The reference-pointer and virtual-table batch proves 143 functions across
4,433 placements, covering 329,220 bytes by placement. It includes
reference assignments, free-list deletion, constructors and destructors.
The gate recompiles the sources, links all placements and reproduces the
31 affected modules and the USA disc hash.

The shader and renderer batch adds 54 compiled function units at 1,054
placements, covering 117,304 bytes by placement. This includes shader
profile constructors, shader loading, texture table access and reference
pointer destructors. All 31 rebuilt modules and the pinned USA disc
match. The renderer and IFF alternatives remain in `nonmatching/levels/`.

A further 41 bounded leaf functions cover lists, input, color interpolation,
geometry, texture flags and byte comparisons. Their 876 USA placements
cover 50,152 bytes. All affected modules and the disc reproduce the pinned
bytes. The mesh accessor remains in `nonmatching/levels/` with its measured
difference.

The allocation and link batch adds 57 compiled functions at 920
placements, covering 54,184 bytes by placement. It includes allocator
callbacks, resource release, shader data access and link setup. All
rebuilt USA modules and the disc reproduce their retail hashes. The
aligned-word debug flag attempt is retained in `nonmatching/levels/alternatives/`.

The engine-utility batch adds 29 function units at 838 exact placements
and 39,752 bytes by placement. The newly proved short return routine
uses the previously qualified four-byte alignment profile at all 30
placements. The rebuilt USA modules and disc match their reference hashes.

The callback and relocation batch adds 70 function units at 942
placements, covering 44,700 bytes by placement. The lot includes
reference setup, release callbacks, render-list forwarding and
specializations of authored utility functions. The 31 USA modules and
the reconstructed disc match their retail hashes.

The virtual-dispatch batch adds 45 function units at 1,222 placements,
covering 53,944 bytes by placement. The matched C includes constructors,
serialization diagnostics, direct forwarding and animation virtual calls.
Every affected USA module and the rebuilt disc match their reference bytes.

The renderer-data batch adds 74 function units at 769 placements,
covering 32,988 bytes by placement. It includes per-module renderer
layouts and shared getters for UI, sound, CRC and memory-card state.
All affected USA modules and the reconstructed disc match retail.

The delegation batch adds 184 function units at 2,289 exact placements
and 112,764 bytes by placement. The C sources cover single-call wrappers,
short sequences of typed calls and constructor initialization. Six
constructor variants remain in `nonmatching/levels/`. The rebuilt USA
modules and disc reproduce their retail hashes.

The S055–S062 wave now has 112 C sources at 2,030 level placements: 88 sources
had already been staged, and 24 were integrated after this wave was resumed.
Each final source was independently recompiled at every placement, with
1,290/1,290 placements for S057–S062 and 740/740 for S055–S056. The targeted
placement gate accepts all 2,030 bounds and detects no overlap. The targeted
module gate reassembles the 31 affected modules, replaces those placements,
recovers the retail bytes in every module, and reproduces the pinned USA disc
SHA-256. This is a scoped gate for this wave; it does not recheck every older
C source or claim that all candidate bodies have been translated.

Eight candidates are retained in `nonmatching/levels/`: seven reported as
parked and one 24-byte interval whose proposed source defines an adjacent
function. The latter needs a boundary review and earns no C credit. The
current generated unit tables report 7,629/25,377 level functions and
587/3,819 boot functions with accepted C. The private reports for each lot
retain the first differences and reopening conditions.

The two shared functions from the rac5 twin review, `PAUSEMODE_GetScaleFX__Fv`
and `GetAABBFromPyramid__FP4VEC3T0PC4VEC3N42`, are linked at all 31 level
placements each. Their sources were recompiled on this branch after bringing
in `main`; the 31 affected modules and the pinned USA disc hash are unchanged.

GCC's public `__muldi3` source now serves 31 level placements and its distinct
boot copy. The reviewed `longlong.h` multiplication primitive is the narrow
runtime-library exception described in `AGENTS.md`; the source and its
preprocessed form are checked by `tools/c_source_policy.py`. The 31 level
placements and the boot body retain their exact linked bytes. The rebuilt boot
and all affected modules match the pinned USA programs, as does the disc hash.

## 1. Where things are

| Element | Path | Role |
| --- | --- | --- |
| Public repository | this repository | authored sources, tools, documentation |
| Working clone | `LOCAL.md` (git-ignored) | the checkout the root integrates from |
| Local target | `LOCAL.md` (git-ignored) | the game image, the pinned hashes, the toolchain |
| Private workspace | `LOCAL.md` (git-ignored) | extracted modules, bounds, lots, agent dossiers |
| Anchor | `docs/state.md` | this file |

The private workspace is local-only on purpose: the project publishes written
source, tools and metadata, never retail bytes, listings or raw reports. Its
layout is described in `work/README.md`; the repository holds only the
templates of that layout.

## 2. What is pinned

Every value below is measured, and every measurement is repeatable with the
command written next to it.

- [x] **The target and versions.** The primary target is `SCUS_976.23`,
      *Ratchet & Clank: Secret Agent Clank* (USA, NTSC, `SYSTEM.CNF` version 1.00).
      ISO of 4 268 916 736 bytes, SHA-1 `6f4a37c8157e3e1214abed01406cbfce42e22cc6`.
      The European release `SCES_554.96` (PAL, 50 Hz, 4 005 429 248 bytes,
      SHA-1 `ba1ca463f0900b61eaedf875f1791672979ae0d3`) is also tracked. Both are
      managed via `tools/versions.py`, `tools/version_check.py`, and `config/versions/`
      (see `docs/setup/versions.md`). Pinned in `config/target.json` and `config/versions/`.
- [x] **The identity check.** `tools/disc.py` and `tools/versions.py check`
      verify images against the pinned targets; `tools/rel.py` validates
      module headers and tables.
- [x] **The extraction.** The disc holds 31 SNR2 modules under `BIN/`:
      `FE.REL` (the frontend) and `LEVEL1.REL` … `LEVEL32.REL` (no 6, no 12),
      plus the boot ELF, the Bink videos, the FSB banks and `IMAGE.ZIP`.
      `tools/rel.py` reads the module tables; the modules themselves stay in
      the private workspace.
- [x] **The symbol and boundary sources.** The module symbol tables give the
      named entries; the relocation tables give the code boundary and the
      call targets. `tools/code_intervals.py` derives the code interval of
      every module from the jump relocations; `tools/function_inventory.py`
      turns the candidate entries into bounded bodies.
- [x] **The toolchain.** The GNU EE chain pinned by the sibling project
      (`gnu-ee-20261015`, `cpp`/`cc1`/`as`) with the SN ProDG linker, flags
      `-quiet -O2 -G0`. It is a **candidate** profile for this game: it
      reproduces retail bodies byte for byte, and it is not yet qualified on
      the complete program.
- [x] **The gates.** The **body gate** exists and is strict
      (`work/E0/harness.py`): it compiles one source, links it at the
      measured offset, resolves the fixups from the retail tables and
      compares every byte. The **placement gate** exists
      (`tools/placement_gate.py`): it checks that every proved body lies in
      the code interval, that its extent is the measured one, that no two
      placements of a module overlap, and that the published source still
      compiles to the retail bytes. The **module gate** exists
      (`tools/module_gate.py`): it rebuilds every module that carries proved
      bodies from its published sources and requires the result to equal the
      retail module, hash included; with `--image` it writes the rebuilt
      modules back into a copy of the disc, at their recorded extents, and
      requires the image to hash to the pinned retail hash -- it does, for
      the four modules that carry proved bodies. The **assembly baseline**
      is qualified
      for all 31 modules (`tools/assembly_baseline.py`): every candidate
      code interval rebuilds byte for byte, 69 483 520 bytes in total. The
      **complete-program gate** exists (`tools/complete_gate.py`) and it
      **refuses**: it requires that every bounded candidate body of every
      module come from a C source, and 299 311 of them still come from the
      assembly baseline.  Its coverage report (`tools/coverage.py`) is the
      number the campaign drives down, and no body is promoted until the
      gate passes.
- [ ] **The tests.** The repository guard exists
      (`python3 tools/check_repository.py`). The unit tests of the tools are
      still missing.

## 3. State of the campaign

### One source per function (2026-11-14)

The sources now follow the rules of the sibling projects: one definition per
function, linked at every placement (`AGENTS.md`, "One definition per
function").

- **Before.** The level tables held 482 sources for 2 854 placements. Many
  of them were per-level copies of one function that differed only in their
  local address names (`ACTOR_Update__Fv.c` and four `ACTOR_Update__Fv_LEVELnn_*`
  copies). At the same time, 1 090 placements were credited to a source named
  after *another* function with the same bytes (`Play__12AglMovieBase.c`
  covered `Ps2BinkBufferUnlock__8AglMovieP13PS2BINKBUFFER`). In the boot,
  8 sources covered 85 addresses.
- **The function units.** `tools/function_units.py` cuts every module's
  candidate code into functions, fragments and zero padding. It identifies
  each level function across the modules by symbol, size and
  relocation-masked shape, and writes one row per function
  (`config/levels/units.tsv`, `config/boot/units.tsv`). The candidate code
  holds 25 377 level functions (7 358 732 bytes, 17 853 of them shared by
  several modules) and 3 819 boot functions (644 004 bytes). Zero padding
  is left out: 538 928 bytes in the levels, 6 928 in the boot.
- **One source each.** Each of the 410 level functions with accepted C now
  has one source, named after its own symbol, in `src/levels/shared/` (380)
  or in its module's directory (30). Local names carry the tag of the module
  they were read in (`func_L13_049CA0`). At the other placements the gate
  takes their value from the relocation of the same site. The 265 boot
  functions have one file per address, `src/boot/func_<address>.c`.
- **Every placement.** Each source was proved at **every** placement of its
  function in the 31 modules: 10 365 level placements, all exact. That is
  the 2 854 already accepted plus 7 511 copies that no source covered
  before. The boot's 265 placements are exact too. A second, independent
  run with the final file names (10 630 placements) and `tools/build.py
  --check` confirm the published objects.
- **Counted once.** The progress report has one unit per function. A
  function counts when its source is linked at every placement: 675 of
  29 196 functions, 33 560 of 8 002 736 bytes (0.42 %). The earlier figure,
  41 364 bytes (0.57 %), counted each per-level copy as a separate source,
  against a denominator that counted it once. The PAL report keeps the
  denominator and no matched C, because no PAL gate exists yet.
- **Hygiene.** The source headers no longer carry instruction listings or
  French notes. The GCC and newlib forms are credited in
  `THIRD_PARTY_NOTICES.md`. The profile table no longer records private
  paths. Two boot sources lost a `register` keyword that the C policy
  refuses (still exact).

- **Foundation (E0) is delivered**: 31 modules read, 409 233 candidate entry
  intervals, 64 714 676 bytes of bounded bodies by placement, the shortlist
  (930 targets, 453 of them shared with another placement), 62 lot tables,
  the harness, and its negative control (a body with the wrong value is
  refused at the exact byte that differs).
- **The assembly baseline is qualified**: the code interval of each of the
  31 modules rebuilds byte for byte (69 483 520 bytes). Every C body is
  therefore measured against a code region that is known to be the retail
  code.
- **Wave 1 is done** (lots L01, L03, L05, L07): 49 placements of 28
  distinct sources are proved and published in `src/levels/bodies/`, with
  the placement table `config/levels/bodies.tsv` (1 760 bytes by
  placement). The root re-measured every claim before publishing it, and
  the placement gate passes on the result.
- **The boot scope is open.** The boot is a linked ELF without a symbol
  table, so its candidates are measured, not named: 3 821 intervals (1 665
  call targets and 3 620 code pointers in the data), 3 214 of them bounded
  (`config/boot/summary.json`). The boot lots proved 91 placements of 20
  distinct bodies, published in `src/boot/bodies/` with the table
  `config/boot/bodies.tsv`. The boot rebuilt with those bodies has the
  pinned retail hash.
- **Wave 2, wave 3, wave 4 and wave 5 are running** (thirty-two lots):
  2 470 placements of 168 distinct sources are proved and published (the
  level modules and the boot), 54 564 bytes by placement. The root
  re-measured every claim before publishing it, and the placement gate
  passes on the result.
- **The families were expanded.** A body that is proved once is carried by
  many placements of the disc; every one of them is **re-measured on its
  own bytes** with the published source, and a placement whose relocation
  context differs is simply refused. The expansion added more than 200
  placements from the sources already proved.
- The proofs are **body-level**. The program-level gate is pending, so the
  published numbers are not promoted and no percentage is published.

### The pinned chain is a neutralised build

The chain the campaign uses is the *no-pad* build of a reconstructed EE
compiler tree.  The tree it comes from carries an `ASTRA` patch series that
reproduces the SN retail behaviour of the R5900; the no-pad build
neutralised one of its anchors:

```
  /* the ASTRA P1 anchor, in the tree the chain comes from */
  if (TARGET_MIPS5900)
    for (regno = GP_REG_FIRST; regno <= GP_REG_LAST; regno++)
      mips_reg_mode[regno] = TImode;      /* 16-byte stack slots */

  /* the same anchor, neutralised in the pinned build */
  if (0 && TARGET_MIPS5900)
    mips_reg_mode[0] = TImode;            /* 8-byte stack slots */
```

That is the whole story of the two scopes: the level modules were built
with 8-byte slots and the boot with 16-byte ones, and the *same tree* holds
both configurations.  The un-neutralised build (with the blanket two-nop
division rule of the sibling project) is a candidate route for the boot; it
is registered in the private profile table as `astra-divpad`, and it is not
a profile until it is measured.

The tree carries a single machine description, with no floating-point
hazard model: the reconstructed chain has no way to emit the retail's
division padding at all.

### A class that had never been measured

The retail's prologue saves the **general purpose registers before the
floating-point ones** -- `sd $s0, 0x10($sp)`, `sd $s2, 0x20`, `sd $s4,
0x30`, `sd $ra, 0x38`, then `swc1 $f23, 0x58`, `swc1 $f22, 0x50`, `swc1
$f21, 0x48`, `swc1 $f20, 0x40` (measured on LEVEL11.REL 0x07F620).  The
pinned chain does the opposite: its `mips.c` carries a fix made for
another game ("RAC2: FPR saves precede GPR saves").

None of the bodies proved so far saved a floating-point register, so the
class had never been measured -- the HUD and DRAW family was out of reach
without anyone noticing.  The route that opens it is **one line** of the
compiler (the condition of the save pass); the root measured its control
over the whole table, 206 of the 206 sources of the level modules stay
exact, the four that differ being the bodies that need another route.

The class holds **30 125 bounded bodies** -- nearly ten per cent of the
program, and the largest class left.  It is registered as a profile
(`config/toolchain.json`, id `gnu-ee-20261015-gprfirst`) and the wave 6
works it (lots `w6c/F*`).

### The program rebuilds byte for byte

The complete-program gate rebuilds every module -- its code interval
rendered as R5900 assembly, assembled with the assembler of the SN,
linked, with the proved C bodies written over it -- and writes the result
back into a copy of the disc image.  The rebuilt image hashes to

```
128abfa2fb8eb4dc253513d3beb9029dfb8698966ecc7b8266230e8739b8e908
```

which is the hash of the retail disc, pinned at the start of the
campaign.  **The program is reconstructed byte for byte**: the proved
bodies sit exactly where the retail has them, and the rest of each
module is what the retail has.

The gate still refuses, and it must.  What it measures is *where the
program comes from*, not whether it is right: 297 318 bodies still come
from the assembly baseline rather than from a C source.  The
reconstruction proves the first half of the question -- the bytes are
exact -- and the coverage is the second.

### The vector bodies are not reproducible in pure C

A research agent closed the class of the bodies written in the vector unit's
instructions (`lqc2`, `sqc2`, `vmulax`, `vdiv`, `vwaitq`).  The evidence:

- the machine description of the pinned chain holds 341 instruction
  patterns and **zero** occurrence of `lqc2`, `sqc2`, `vmulax`, `vdiv`,
  `vwaitq` or of the word "vector"; the same is true of `mips.h`, `mips.c`
  and of the whole compiler tree;
- there is no legal way in: `TARGET_SWITCHES` and `TARGET_OPTIONS` carry no
  vector option, the ISA ceiling is MIPS IV, there is no target `pragma`,
  and the only wide mode the target accepts is `mode(TI)`, which gives the
  integer quadword `lq`/`sq` and not COP2;
- the four compilers of the workstation leave no vector trace in their
  binaries (`strings` finds none), while `mul.s`, `div.s` and `cvt.s.w` are
  there;
- the source the sibling project actually built has a machine description
  whose hash is identical to the pinned one: the COP2 instructions are known
  to the *assembler* only, never to the compiler.

The class is therefore **not** a source-form question: 64 bytes of COP2
appear at the same address of the boot and in thirty levels, and a scalar C
body compiles to pure FPU.  It can only reopen if a vector mode becomes
visible in C for MIPS **and** the machine description carries the COP2
patterns **and** the "pure C, no asm, no `.word`" rule is lifted.  Until
then it is a closed class, not a pending one.

### The boot's long tail

The boot holds 3 821 bounded candidate intervals -- 563 872 bytes of
bodies, more than every level module together -- and 111 of its bodies
are proved.  Measured over the 2 166 prologues of the boot, the frames
are distributed as:

- **1 374** in 16-byte slots with `sq`/`lq` -- the route `prodg2953` (63 %);
- **373** in 16-byte slots with `sd`/`ld` -- the route `sdk991111`;
- **351** in 8-byte slots with `sd`/`ld` -- the pinned chain;
- **68** without a frame -- exact on every route.

The first lot of that tail proved **15 of its 15** targets, which makes
the boot the most productive seam of the campaign: 208 lots of it are
waiting (the private kit holds them).

### The boot and the modules are not the same build

The boot keeps its frames in **16-byte slots** (`sq`/`lq`, `$ra` on top),
where most of the level modules keep **8-byte slots** (`sd`/`ld`). The cause
is the register mode of the target: the GNU EE 2.9 tree of the pinned chain
neutralises the R5900 anchor `mips_reg_mode[0] = TImode`, and two other EE
compilers keep it.

**But the level modules are not homogeneous either.** A survey of the
spacing of the stack slots (`tools/slot_spacing.py`) reads every function
prologue of the 31 modules and finds two families:

- **129 856 prologues** reserve their slots **8 bytes apart** -- the
  family the pinned chain reproduces;
- **7 208 prologues** reserve them **16 bytes apart** or more -- 5 % of
  the functions, spread over every module.

Both families save with `sd`, which stores eight bytes: it is the *spacing*
of the slots that differs, not the width of the store. The wide family
holds **5 822 bounded bodies** -- the largest class left in the campaign --
and the route that reproduces it is the one the boot already uses,
**`sdk991111`** (Sony EE-GCC 2.9): the wave-5 lot `w5/L02` measured 84 of
the 400 bytes of FE.REL 0x0C5EA8 identical with it, the first difference
being a branch distance and not the frame. The wave 6 works that family
(lots `w6b/V*`).

Reading the spacing takes care, and the survey was wrong three times
before it was right: only the *stores* of the prologue count (the loads of
the epilogue do not), the window has to stop at the first call and at the
second frame adjustment (or the next function leaks in), and the argument
registers the frame saves (`sd $a0,0x60($sp)`) count as well.

| profile | chain | what it reproduces |
| --- | --- | --- |
| `gnu-ee-20261015` | the reconstructed GNU EE chain of the sibling project | the level modules (8-byte slots) |
| `prodg2953` | SN ProDG ee-gcc 2.95.2, from the compiler depot of the sibling workspace | the boot (`sq`/`lq` frames) |
| `sdk991111` | Sony EE-GCC 2.9-ee-991111-01, from the same depot | the boot (16-byte `sd` frames) |

The control is clean: the four frame-less bodies of the boot lot are exact
on the three chains alike -- they do not discriminate -- and the four that
carry a frame are exact only on their own chain. The profile is therefore
chosen **per source**, and the placement table records it per row. The
three profiles are pinned by hash in `config/toolchain.json`.

This is the strongest toolchain evidence of the campaign so far: the retail
build used at least two compiler configurations, and the campaign can
now name them.

The converse is measured too: the boot's two chains do **not** apply to the
level modules. Tried on a parked module body, both differ from the retail
at the very first byte -- the prologue -- because the modules keep 8-byte
slots where those chains keep 16-byte ones. The division padding of the
modules therefore belongs to a third configuration, still unnamed.

**And the boot is not homogeneous either.** `tools/slot_survey.py` measures
the slot width of every bounded body of the boot:

| slot width | bodies | where |
| --- | --- | --- |
| 16 bytes (`sq`/`lq`) | 1 146 | contiguous runs, the largest 0x00133518..0x00137D10 |
| 8 bytes (`sd`/`ld`) | 651 | contiguous runs, the largest around 0x0019B658 |
| both | 267 | mixed bodies |
| neither | 1 150 | bodies without a frame |

The two families live in **contiguous bands**, which is the signature of
two compilations inside the same executable. The route is therefore chosen
per body, and the survey is what tells which family a body belongs to.

### The bugs of the retail are part of the program

The boot's `memmove` is **buggy**: the forward copy adds the length to the
source, the backward copy adds it to the destination. A matching body has
to reproduce the bug, not fix it -- the original behaviour is the
behaviour of the retail program. The same goes for the `break`
instructions the division survey counted (854 of them): they are the
retail's own, not ours.

This is the one place where the campaign must be careful not to "improve"
the game: a fixed bug is a different program, and the hash would say so.

### The divisions of the retail code

A wave-2 lot measured a body that was one instruction short: the retail
puts a `nop` between the setup of the divisor and the `div.s`. Before that
becomes a compiler route, it has to be *measured* across the whole program --
`tools/div_survey.py` does it:

- the 31 modules hold **63 443 divisions**, of which 51 719 are `div.s`;
- of those `div.s`, **71.2 % carry two `nop`, 7.7 % three** (a branch delay
  slot plus two), 7.2 % one, and **13.8 % none**;
- the padding follows a multi-cycle floating-point operation in almost
  every case (`mtc1`, `mul.s`, `swc1`, `madd.s`, `mov.s`: padded every
  time), while an integer operation such as `addiu` is usually bare;
- but the rule is **not** a function of the preceding instruction alone
  (`addiu` and `cvt.s.w` appear on both sides), **not** of the encoding of
  the division (the same `div.s` is 80 % padded in one module and bare in
  another), and **not** an alignment rule either: the address of a division
  is uniformly distributed modulo 8 whatever the padding, and only 48.6 %
  of them are 8-byte aligned.

The conclusion about the *rule* is a negative one, and it is useful: a
blanket "insert two nops before every division" patch -- the route the
sibling project built for its own game -- cannot be right for every body,
because 21 % of the retail's divisions carry one nop or none, and the count
is a decision of the scheduler rather than a function of the code around it.

**The blanket route is a route nonetheless**, and the campaign uses it where
it holds.  Two things were measured on it:

- it is a **superset** of the pinned chain on the level modules: every one
  of the 158 sources the pinned chain proves is still exact with it
  (158/158, no break);
- it **completes** the bodies whose divisions all take the two-nop form --
  `MobyUtil_IsShotClear__FPC4VEC3T0b` (256 bytes) is exact with it, and
  stays parked with the pinned chain, whose compiler emits no `nop` at all.

The route is therefore recorded as a profile with its cause, its provenance
and its control (`config/toolchain.json`, id `divpad`), and it is used per
source, the way the sibling project does.

**And the contextual rule exists.**  A second route (`divpad-contextuel`)
was built on a copy of the pinned tree, with a 226-line patch that gives
the division family the retail's two instruction slots (`dslot` in
`mips.md`, a `MACHINE_DEPENDENT_REORG_AFTER_DBR` hook) and fills them
from the context: three nops when the producer is a branch, one when it
is a floating-point operation the division reads, none when it is a
conversion, two otherwise.  The retail's `rsqrt.s` family always takes
the two slots.

- it is a **superset** of the pinned chain on the level modules: 191 of
  the 191 sources stay exact, no break;
- it **proves the class the blanket rule misses** -- the bodies whose
  division carries a *single* nop -- `GADGET_GetParametricXPToNextLevel`
  among them, now published with its six placements.

Its rule is a *model* of the retail's behaviour rather than a
reproduction of it: over the 51 719 divisions of the program it agrees
with the retail on 78.2 per cent, 93 per cent of the single-nop class and
99 per cent of the three-nop class.  The class it serves worst is the
one with no nop at all (30 per cent), where the division sits right
against its producer.

**The MIPS level is not that route.** The EE target refuses `-mips1` and
`-mips2` outright ("Only MIPS-III or MIPS-IV CPUs can support 64 bit gp
registers", the R5900 has 64-bit general purpose registers), and `-mips3`
and `-mfp32` change nothing in the body. The hazard nop belongs to the
scheduler of the retail compiler, and it is not reachable by a flag on
this target. Both measurements are in `config/toolchain.json`, under
`trials`.

### What the first wave measured about the compiler

Four classes of difference showed up, and they are worth keeping:

| Class | Example | Reading |
| --- | --- | --- |
| one bit of a branch | `LEVEL10.REL:0x0490C0`, 255/256 bytes: the retail uses the *likely* form of the COP1 branch | the same routine is exact in `LEVEL1.REL:0x0490C8` and in `LEVEL19.REL:0x0490C0`; the modules are near-copies, not copies |
| a copy in a distinct register | `GADGET_IsModToBeInstalledAtSlot__FUiUiUi`, 128 bytes | **solved by lot L35**: the retail keeps the result of the comparison in `$v1` and copies it into `$s2`. The source form is a local pointer to the array, an `int` temporary, and an `unsigned long long` return. The compiler then produces the copy and the single-instruction return. It was parked in eight lots before that form was found -- it was a *form* question, not a toolchain one |
| register and scheduling | `LEVEL10.REL:0x033B10` (now proved) | the retail computes the address in two steps (`data+0x30` then `+slot*4`) and keeps the comparison result in the register of the comparison: a difference of source *form*, not of option |
| early return | `LEVEL11.REL:0x0337E8`, 255/256 bytes | the retail skips the restore of `$ra` on one path: a *sibling call* shape |
| the order of the writes | `ICONHORMENU_AddItem`, 400 bytes, exact in four modules | the retail writes the stack arguments **before** the register ones; the natural order of the parameters allocates the registers differently. The order of the writes decides the allocation |
| a comparison kept in a register | `GADGET_IsGadgetOfChar`, 256 bytes, parked in every module | the retail develops `x >= C` into a *value* (`slti` + `xori`) and keeps the flag in `$v1`; the pinned chain develops it into a *branch* and turns `if (c) d = 1;` into `movn`. **Nine EE chains were tried** (the pinned one, ProDG 2.95.2, the SDK 2.9, the three of the depot, the three of the sibling project) and all of them behave the same way: this is the hardest open body, and the difference is not a toolchain one |

A candidate profile change needs a measured cause, a known provenance and a
regression control before it is used. The `-mdebugc` route has the first
two; the control run over the 49 proved placements is the next step.

**The `-mdebugc` control is measured.** Recompiling the 49 proved bodies
with `-O2 -G0 -mdebugc` keeps **49/49** of them exact: the option breaks
nothing that is proved. It does **not** unlock the parked bodies either:
on the two `sltiu` bodies the first difference moves *earlier* (body byte
48 to body byte 4), because the option also changes the frame. The verdict
is therefore: a candidate route, not a profile. Reproduce it with
`work/E0/trial_mdebugc.py` and `work/E0/trial_mdebugc_bodies.sh`.

**And the route was the wrong question.** Lot L35 later found the *source
form* of the same body, and the body is now exact at every placement of its
family, with the pinned chain and without any option. The `sltiu` idiom
was never a toolchain question: the retail keeps the result of the
comparison in `$v1` and copies it into `$s2`, and the copy is what the
source form has to ask for. The option was a red herring that cost eight
lots their best candidate -- the method says to recover the authentic form
first, and this is what that means.

## 4. What is next

1. **Close the coverage.**  The current unit tables leave 13,952 level
   functions and 2,953 boot functions without accepted C
   (`tools/function_units.py`).  One source serves every placement of its
   function, so a new match covers all of its copies at once.  The
   complete-program gate passes when that number is zero.
2. **The `-mdebugc` route.** The measured cause is known, the regression
   control over the proved placements is done (49/49), and the route is
   refuted by the source form that lot L35 found.
3. **The remaining classes.** The `div.s` hazard pad is a scheduler
   question; the switch tree of `GADGET_IsGadgetOfChar` is not a toolchain
   question (nine chains agree); the vector bodies need a machine
   description that the pinned compiler does not have.
4. **The boot executable.** Its own scope is open: 244 of 3 214 bounded
   bodies are covered, and the two slot widths mean two chains.
5. **The queue is fresh.** `tools/shortlist.py --exclude` leaves out the
   bodies that are already proved, so the next wave works on fresh targets.

## 5. Resume checklist

If a session is interrupted:

1. `ls work/w1/*/RAPPORT.md` and read the reports.
2. `cat work/w1/*/resultats.tsv` for the measured table.
3. A body proved but not integrated: re-prove it with the harness, then hand
   it to the root. Do not re-run the foundation lot.
4. Update this file before stopping.

## 6. Open decisions

- The reference is the USA disc; a European revision could be a second
  target, but the pins of `config/target.json` are per-image.
- The program is one boot executable plus 31 relocatable modules; the
  complete-program gate has to treat both.
- The retail compiler identity is still unknown: the pinned chain reproduces
  the bodies it was measured on, and nothing more.
- Whether to qualify the rac5-sm-decomp build variants that link retained
  attempts exactly (`gnu-ee-trial-divpad-blockmove`, `span5`, `span5b`,
  `gnu-ee-trial-static-arg-save-order` and others), and whether
  `rac5-sdk991111sync` may serve level bodies. Each needs a measured cause
  and a regression control over the proved bodies; the candidates are the
  records in `nonmatching/levels/` that name a route.
- Whether `linelabels` should replace the older level routes. It reproduces most
  of their sources, but 397 sources still need another route.
