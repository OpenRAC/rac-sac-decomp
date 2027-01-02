# Initialised data in C

Each object of the initialised data has one array definition under `src/data/`, with a name, a
type and a comment, and no value. For example:

```c
WeaponRow weapon_rows[] = {
#include "data_inc/D_L01_00204968.inc"
};
```

The values are the game's. They come from the contributor's own
[disc dump](../setup/versions.md): `verify` writes them as include files under `build/`, which is
never committed. It then compiles the definitions of every program with the compiler of the game
and compares each byte with the disc. One definition serves both releases, the USA one and the
[European one](#the-european-release).

What this proves, and what it does not:

- The definition, with its type and its size, reproduces every byte at each recorded place.
- Another type can give the same bytes. The comparison says nothing about original names or
  types that the disc does not name, and the values are not found independently of the disc.
- The [program gates](gates.md) still take their data from the disc.

## Reproduce the comparison

Dump the disc with `tools/versions.py`. The tools are those of the profile `prodg2953-data` in
`config/toolchain.json`, which pins each file: the GNU EE preprocessor and assembler, the ProDG
2.95.3 C compiler, and wibo, a loader that starts the Windows compiler on Linux (optional where
the compiler starts directly).

```sh
python3 tools/data_in_c.py verify --cpp "$CPP" --cc1 "$CC1" --as "$AS" --windows-runner "$WIBO"
python3 tools/gen_progress_report.py
```

On Windows, `--wsl DISTRO` (and `--wsl-user USER`) runs the tools in WSL, with absolute Linux
paths. `-j N` compiles N programs at a time. `--version us` or `--version pal` compares one release
and needs only its disc; the measurement of the other one stays as it is.

The tool checks the hash of every program and of every tool. For each program it writes the
includes to `build/data/<version>/<program>/data_inc/`, puts them in its definitions and compiles
one translation unit with a check of every size. Each object must have the bytes and the size of
the disc, before relocation: a word that holds an address is the word that the file stores. A
block that differs gets no credit, and the command fails.

## Names

`config/levels/data_blocks.tsv` and `config/boot/data_blocks.tsv` say where each block is:
program, offset, size, label. `config/versions/pal/` has the same two tables for the European
release. One object in many programs has one label and one definition, and its length can vary. The
label is the symbol of the disc when it has one (`g_identityMatrix3`). Otherwise it is made from the
module and the offset of the object's first place, such as `D_L01_0021AE00`.
[`config/data_in_c.tsv`](../../config/data_in_c.tsv) gives the element type, the source and the
C name of each label.

The 14,822 definitions have 177,987 places in the USA release and 178,357 in the European one.
2,814 have a symbol of the disc, 11,501 a name that describes what the code does with the object,
and 507 keep the label: nothing says what they are for, or they are zero and nothing uses them.

- A symbol of the disc is the name, too. C refuses the dot of a variable that is static in a
  function (`_Q23Ape12Inst__3Ape.0$s_ape`); the name has an underscore there.
- A descriptive name is no original name. As a rule it begins with the class that uses the object,
  as the symbols of the functions write it. Two objects never share a name.
- Code can name an address inside an object, and two objects can touch where no code names the
  border. `config/data_joins.tsv` (261 pairs in 157 objects) and `config/data_cuts.tsv` (58 rows)
  hold the reviewed corrections for both releases, which `tools/data_places.py --join` applies. In
  the cuts, an offset such as `8/120` is for the blocks of that second size only: the linker can put
  other constants behind the same object in another program. After a join, `tools/data_in_c.py split`
  keeps the definition of the first piece and removes the others.
- A source holds the objects of one subject: the class or the family that their symbols name, or
  the one of the code that uses them. An object without such a clue between two objects of one
  subject belongs to it, because the linker keeps the data of a source file together. `various.c`
  holds the small subjects of a folder, `unnamed.c` the objects without any clue. Objects of
  several programs are in `shared/`.

## Records

`include/data/` has 680 records in 17 headers, one header for each subject: `particles.h`,
`enemies.h`, `heroes.h`, `hud_and_menus.h` and so on. 5,641 definitions have a record or a
pointer as their type.

- The symbols of the disc name the types of the functions' parameters, so they name the type of an
  object that the code passes: `DUST_Config`, `Alert_Config`, `ACTOR_Type`. Such a record has this
  name, and the other names are descriptions.
- `...Slot` is a record with the padding that the linker puts before the next object.
- A field whose use is not proved is `unk_` and its offset.
- `pointers.h` names the addresses by what they point to: text, data, function, object, type.

## The European release

Both releases link the same files in the same order, and no European source declares another layout
for an object of the initialised data. So the objects are the same ones, at a distance that changes
at about twelve places in a module. The European tables keep the label, the name, the type and the
definition of the USA object.

| | |
| --- | ---: |
| Labels that both releases have | 14,800 |
| Labels that only Europe has | 18 |
| Labels that only the USA release has (alignment) | 4 |
| Labels with a length in Europe that no USA program has | 39 |

- **Other values.** 1,328 objects of the modules hold other numbers or texts: the speeds and the waits
  for 50 pictures per second, the numbers of the messages, the names of the language files, the
  product code. The label says that it is the same object of the source, not that the values are equal.
- **Another length.** Five objects are longer because of the twelve languages: the letters of the
  languages (twice), the names of the two startup films, and the switch that picks a language.
  The other lengths differ by the zeros that align the next object.
- **Only in Europe.** Five objects of the screen that chooses the language, five numbers of the
  quick select ring that fit long names into their window, the letters of two languages, and
  the switch of the startup options. Their names describe what the code does with them (no code
  reads `language_screen_numbers`). The other five are the zeros at the end of a module.
- The symbols of data are the same in both discs, and each of them stands at the same label.

A label that only Europe has starts with `D_PAL_`: `D_PAL_L01_0025F248` is an object at that offset
of the European `LEVEL1.REL`.

## Edit a definition

```sh
python3 tools/data_in_c.py set D_L01_001F3FAC --type f32 --name run_speed --comment "Running speed by state."
```

Use the label to name the block. With several labels, `--type` and `--comment` apply to each. After
a change of names in `config/data_in_c.tsv`, `python3 tools/data_in_c.py rewrite` refreshes the
declarations and keeps the comments. Run `verify` after an edit. The type must fit both releases:
`set` compares it with the values of the discs that you have, and with the sizes of all places.

- Names, types and comments need evidence, as in the code ([evidence.md](evidence.md)).
- Never put a value of the disc in a comment, a source or a table. Comments hold no number.
- The scalar types are `s8`, `u8`, `s16`, `u16`, `s32`, `u32`, `s64`, `u64`, `f32` and `char`.
- A record is a plain `struct` or `typedef struct` in `include/data/*.h`, with one declaration for
  each field. Nested records, pointers and arrays with a decimal bound are supported, and two records
  can point to each other. Padding that is not zero needs a field of its own. The tool checks the
  layout at every place, and the compiler checks the sizes.

## Make the tables again

```sh
python3 tools/data_places.py --objects <USA objects> --own-objects <European objects>
python3 tools/data_in_c.py split
```

`tools/data_places.py` finds the places from the two dumps and the objects of `tools/build.py --out`;
the European ones come from `--version pal --out`. With `--version us` it writes the USA tables alone
and needs nothing of the other release. A block starts at each address that the code or a pointer of
the data uses, and at each symbol of the disc. A run of text that nothing uses is one block, and so
is the version mark of a library of the console. Places of several programs have one label if they
have the same symbol, if the same source uses them, or if equal content stands in the same order
between two such places. Equal content does not unite two places with different symbols or with
different users.

The USA release is labelled first and alone, so the European one cannot change its tables. Then each
European program follows the same USA program. What a symbol, a source or a name identifies in both
gives the distance; a source under `src/pal/` counts as the USA source of the same path. Between two
such places at one distance the European blocks are the USA ones, whatever their values. Where the
distance changes, equal content comes first, then blocks of one size with addresses at the same
offsets if both releases have as many of them, then a single block that is left on both sides.
Whatever is left is a European object.

`python3 tools/data_in_c.py split` adds the definitions of new labels and keeps every name,
type, comment and source that is there. The type comes from the declaration that the code uses,
when it is the only one and fits every place. Without one it is `char` for text, `f32` where every
word is a number with few decimals, and else the widest unsigned scalar that the addresses allow,
which says nothing about the meaning. A word that holds an address is neither text nor a number. A
block that is zero everywhere is written `{0}`.

## What is counted

Of the boot executable: `.data`, `.rodata` and `.gcc_except_table`. Of a module: everything from the
end of the code to the start of the zero-filled memory, which this format stores in the file as
a long run of zeros at the end. Not counted: that memory, the symbol names and tables, the
program's own list of linker names (`.sndata`), the overlays of the vector units.

| Release | Programs | Counted bytes | Bytes that match |
| --- | ---: | ---: | ---: |
| NTSC-U | 32 | 16,833,468 | 16,833,468 |
| PAL | 32 | 16,840,892 | 16,840,892 |

The format has no header for the start of the zero-filled memory, so `tools/data_places.py` infers
it: the first multiple of 128 behind the last byte that is not zero. In the 31 modules of each
release no fixup lies behind it, and the first address that the module uses there is at most 16 bytes
farther. An object of zeros at the very end of the data cannot be told from alignment.

Data is counted in each program that holds it, because a program's data is compared as a whole.
Code is counted once per function. So the report keeps the two apart: `total_data` and
`matched_data` are in the total of the release, in `boot`, in `levels` and in the category of
each module. The figures of the code do not depend on them, and data has no unit of its own.

[`progress/data.tsv`](../../progress/data.tsv) has the measurement of each program.

```sh
python3 tools/data_places.py --check
python3 tools/data_in_c.py check
python3 tools/gen_progress_report.py --check
```

These checks need no disc. They prove that the tables cover every counted byte once, and that
sources, catalogue and measurements agree. Only `verify` compares bytes.
