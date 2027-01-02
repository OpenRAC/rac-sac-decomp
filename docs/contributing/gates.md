# The gates of this project

A gate is a private script that rebuilds something and compares it with the
retail bytes. There are four of them, and each one proves something the
others do not. This page says what each gate measures, what it does not
measure, and how to run it.

The vocabulary is in `docs/contributing/evidence.md`: a **placement** is one address in
one module, a **source** is one authored file, and **bytes** are counted by
placement. The three counts are always reported separately.

## 1. The body gate (strict, private)

`work/E0/harness.py`, driven by the wave agents.

```
python3 <private workspace>/E0/harness.py FE.REL 0x1388 source.c
```

It compiles one authored source with the pinned chain (`cpp`, `cc1`, `as`),
links its `.text` at the measured module offset with the SN ProDG linker,
resolves the HI16/LO16 fixups and the imported calls from the retail
relocation tables, and compares **every byte** with the retail body.

- It proves: the instruction sequence and its encoding, at one placement.
- It does not prove: that the placement is right, that the surrounding code
  is untouched, that the data references resolve the same way, or that the
  source is the original one.
- `*** EXACT ***` is the only accepted result. A refusal (exit code 2) is
  not an attempt. A near miss is not a match.
- **Flags per source.** The `profile` cell of `body_sources.tsv` is
  `<profile id>:<cc1 flags>` (`gnu-ee-20261015:-O2 -G0 -fno-gcse`). The
  gates and `tools/build.py` compile each source with its own flags, as the
  sibling projects do (rule 3 still asks for evidence for each choice).
- **One source, every placement.** A level function is found in up to 31
  modules, at a different offset in each. As in the sibling projects, it has
  one source, linked at every placement. A local name carries the tag of the
  module it was read in (`func_L13_049CA0`, `D_FE_0031F560`; tags `FE` and
  `L01`..`L32`), and its address holds in that module only. Data without a
  symbol may have a description in place of the `D` (`soundTable_L03_3D5AF0`);
  the tag and the address stay. The compiler orders some address loads by name,
  so where the order depends on the description the header says that the name is
  ours. At the other
  placements the gate takes its value from the retail relocation of the same
  site. Imported and exported names resolve by name everywhere. An untagged
  address name (`func_049CA0`) holds in every module, so it only suits a
  function that sits at the same offset everywhere.
- **C++ sources.** A `<unit>.cc` source is preprocessed with `-lang-c++` and
  compiled with the `cc1plus` of its profile. In the private profile table
  such a profile has the key `cc1plus` instead of `cc1`; the gates hand its
  path to the harness as `--cc1`. The object must define the unit under its
  symbol, so a missing `extern "C"` is refused. A constructor or destructor
  has no such name: a boot source that defines one is a class `Unit` with that
  member, and its symbol (`__4Unit`, `_$_4Unit`) stands for the unit.
- **Start-up objects.** The object of a C++ file with static objects holds
  more than the unit: the objects as zero-filled data, the constructors the
  compiler made, and `_GLOBAL_$I$...`. The harness cannot place these, so the
  three gates below compile and compare such an object themselves, with
  `tools/startup_object.py`, at every placement. It compares every word and
  every relocation of the unit, the constructors, and the function that calls
  the unit. Each data object carries the module tag of the unit (or a retail
  name) and must lie at the address its name says, on zero
  bytes, without an exported symbol inside and without bytes behind it that
  nothing in the module refers to. It refuses everything else. When the
  module leaves the size of an object open, the placement gate prints a note.
  Alignment hides a difference of less than 8 bytes.
- The negative control lives in `work/E0/preuves/neg/`: a body that differs
  by one constant is refused, and the report names the exact byte.

## 2. The placement gate (public, tracked)

`tools/placement_gate.py`, run by the root before a commit.

```
python3 tools/placement_gate.py --modules <private dir> --bounds <private dir> \
                                --harness <private harness.py>
```

For every row of `config/levels/bodies.tsv` it checks that

- the placement lies inside the candidate code interval of its module;
- the extent is the one the bounds measured, and the row is a bounded
  candidate, not an interval guess;
- no two placements of a module overlap;
- the **published** source still compiles to the retail bytes of that
  placement (the body gate, re-run on the file that is in the repository).

It prints three counts -- placements, sources, bytes by placement -- and
never a percentage.

- It proves: the ownership of the bytes, and that the published sources
  still match the retail bodies.
- It does not prove: anything about the program that contains them.

## 3. The module gate (public, tracked)

`tools/module_gate.py`, run by the root before a commit.

```
python3 tools/module_gate.py --modules <private dir> --harness <private harness.py>
```

For every module that carries proved bodies, the gate rebuilds each body
from its **published source**, writes the linked bytes at their measured
offsets in a copy of the retail module, and requires the result to equal
the retail module, SHA-256 included.

With `--baseline`, the code interval of the module is not copied from the
retail image but **rebuilt from the assembly baseline**: the interval is
rendered as R5900, assembled and linked, and the proved bodies are written
over it. The module that comes out is a rebuild -- of its code -- and not a
copy; its data, which no C source covers yet, is still the retail's.

With `--image`, the gate writes the rebuilt modules back into a copy of the
disc image, at their recorded extents, and requires the image to hash to
the pinned retail hash.  That is the program-level half of the evidence
standard, applied to the whole disc.

**The object hash.** `object_sha256` of the source tables is the hash of the
object that `tools/build.py` makes. A private harness may put each jump table
in a section of its own; the code is the same, but the object, and so its hash,
is not. `tools/build.py --check` decides which hash goes in the table.

- It proves: the bodies belong where they are placed, they do not disturb
  their surroundings, and the module -- and the image that carries it --
  that contains them is the retail one.
- It does **not** prove: that the parts of the program that have no
  accepted source yet are rebuilt from source.  With `--baseline` they are
  rebuilt from the *assembly* baseline, and without it they are still the
  retail bytes.  This gate is the last step before the full rebuild, not
  the full rebuild.

## 4. The complete-program gate (one link of each program)

This is the gate the evidence standard requires before a body is *promoted*:
rebuild the complete program, and require its hash to equal the pinned
retail hash.

For this disc the program is **one boot executable plus 31 relocatable
modules**, so the gate has to treat both:

1. **The assembly baseline** of a module. The candidate code interval of a
   module is disassembled as R5900, assembled with the SN assembler and
   linked; the result must equal the retail code interval byte for byte.
   This proves that the module's code is the code the interval holds, and
   it is the baseline every later C gate stands on.
   **This stage is qualified**: `tools/assembly_baseline.py` rebuilds the
   code interval of all 31 modules exactly -- 69 484 544 bytes -- and
   `config/levels/assembly_baseline.tsv` records the result.
2. **The module rebuild.** Every body of the module that has an accepted C
   source is compiled and linked at its placement; the module is rebuilt
   from the link of the whole set, and the rebuilt module must equal the
   retail module -- including the bytes outside the rebuilt bodies.
   *The module gate of section 3 already does the two halves of this: with
   `--baseline` it rebuilds the code interval from the **assembly
   baseline** and writes the proved C bodies over it, and the result is
   byte-identical to the retail module.  No body is without a source any
   more, except the original assembly routines.*
3. **One link.** `tools/link_module.py` gives all the objects of a program to
   one linker run. The linker lays the functions out in their order, so a
   function has the address that the link gives to its source. The linked image
   must equal the retail image, and the relocation table, the imports and the
   exports of the module must be those of the linked objects.
4. **The disc rebuild.** The boot executable and the 31 modules are put back
   at their recorded extents, and the rebuilt image must hash to the pinned
   retail hash.

```
python3 tools/build.py --cpp <cpp> --cc1 <cc1> --as <as> --profiles <table> --check --out <objects>
python3 tools/link_module.py --modules <private dir> --objects <objects> \
                             --boot <private boot> --image <private image> --out <private dir>
```

**The run of 26 December 2026.** It passes for the 31 modules, the boot
executable and the disc image.

| Step | Result |
|---|---|
| `tools/build.py --check` | 26,225 sources compile, and every object has the hash of the table |
| One link of each program | 329,296 functions in the 31 modules and 3,290 in the boot executable; no problem |
| SHA-256 of the 31 modules and the boot executable | all equal to the pinned hashes |
| Disc image with the 32 linked files at their extents | equal to the pinned hash |
| Assembly baseline (stage 1) | the code interval of the 31 modules, exact |

Where the bytes of the 32 linked images come from:

| Origin | Bytes |
|---|---|
| Code of the sources | 69,473,540 |
| Constants of the sources: strings, numbers, jump tables | 790,776 |
| Original assembly routines, from the disc | 114,468 |
| Zero bytes between functions | 547,468 |
| Headers of the modules, from the disc | 3,968 |
| Other data, from the disc | 56,875,337 |

The gate refuses code that has neither a source nor a row in
`config/handwritten_asm.tsv`, so a missing source is never filled from the disc
in silence. Deliberate errors in one module were all refused: a missing source,
two exchanged sources, one bit of a function, a call to another function, the
name of other data, a function that is 8 bytes longer, one letter of a string,
one entry of a jump table.

An earlier run on the same day gave 68,672,572 bytes from the sources of the
modules and 264,256 bytes of original assembly. That was too little for the
sources: 188 placements, nearly all of them with strings of their own, were
compared in a second step, but their bytes stood with the assembly. The right
numbers of that run for the modules are 68,829,140 and 115,040.

What the link takes from the retail, and so does not prove:

- **The data.** It is the content of the game. This repository does not hold
  game data (`LEGAL.md`), so a rebuild always takes it from the user's own
  disc. What the compiler writes for a source is not part of it: strings,
  constants and jump tables come from the sources. The function pointers in the
  data follow the link, too.
  The initialised data has definitions of its own, which another tool compiles and compares
  with the disc ([data-in-c.md](data-in-c.md)); the link does not use them yet.
- **The addresses of the data.** No source of the code defines them. The gate reads each
  one where the retail code uses it, and all sources of a program must agree
  on it. The symbol tables of the modules have 26,806 of these 154,557 names, and
  312,171 of the 334,494 names of functions: all lie where the link has them.
- **A second name of a function.** Where a caller uses another name than the
  source that defines the function, the gate finds the function at the address
  that the retail code calls, and ties the name to that source. This happens
  413 times in the 32 programs: one shared caller has a callee with another source
  in some modules, or a C++ source gives a member function the name of its class.
- **A few starts.** Where a module leaves more room between two
  functions than the alignment asks for, the script gives the start of the next
  one: 127 places in the 32 programs.
- **17,248 bytes that no code reads.** Some objects have constants or exception
  tables that their code does not refer to. The gate leaves them out, because
  nothing says where they belong.

**A name for each function.** Fifteen short functions had one name for several
copies with the same code, so a caller and a source could mean different
functions. The code of the callers around them shows which copy is which:
`config/levels/unit_copies.tsv` holds the 559 placements that follow from it,
and `tools/function_units.py` reads them.

### The European release

`tools/link_module.py --version pal` does the same for the 32 programs of the European disc. The
places of the functions come from `tools/carry.py` and the tables of
[`config/versions/pal/`](../setup/versions.md#the-european-release): the objects of the USA sources
where the code is the same, and the objects of that release's own table elsewhere. A search result
earns nothing by itself: each program must come out of the linker with the hash of the disc, with
the same relocations, the same imported names and the same exported addresses.

```
python3 tools/build.py --cpp <cpp> --cc1 <cc1> --as <as> --profiles <table> --version pal \
                       --check --out <own objects>
python3 tools/link_module.py --version pal --modules baserom/pal/BIN --boot baserom/pal/SCES_554.96 \
                             --objects <USA objects> --own-objects <own objects> \
                             --image baserom/pal/SCES_554.96.iso --out <private dir>
```

Three things are read from the disc there and not proved by the link, beyond those listed above:
the symbols of the static constructors (`levels/symbols.tsv`), which the compiler draws by chance;
the object hash of the sources that the PS2 assembler of the SDK builds, which changes from run to
run while the code stays the same, so their row has none; and the places of data, which the gate
reads where the European code uses them.

**What this means for promotion** (`CONTRIBUTING.md`). Every source is linked at
every placement, and the programs that contain it have their pinned hashes. The
last condition is about each source on its own: 7.74% of the code uses an
instruction helper or a statement of the original, and many names and types are
still provisional. Such a source is **proved, not promoted**.
