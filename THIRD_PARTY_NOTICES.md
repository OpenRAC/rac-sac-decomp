# Third-party notices

The authored material of this repository is GPL-3.0 (`LICENSE`).

## Reused from the sibling OpenRAC projects

The following files are adapted from the OpenRAC decompilation projects, which
are GPL-3.0. The copyright and licence of those projects are retained.

| File here | Origin | Adaptation |
| --- | --- | --- |
| `tools/check_repository.py` | `OpenRAC/rac5-sm-decomp`, `tools/check_repository.py` | rewritten for this repository's layout and forbidden paths; the checks are structural, as upstream |
| `tools/lot_table.py` | `OpenRAC/rac5-sm-decomp`, wave kit `w18/E1/shortlist18.py` and the lot runner | new tool: the lot-table schema, a structural checker, and a shortlist cutter written for this repository's wave protocol |
| `tools/disc.py` | `OpenRAC/rac5-sm-decomp`, `tools/disc.py` | rewritten: the reader of the ISO9660 image, the file list, the extraction of one file, and the hashes; the target check reads `config/target.json` of this repository |
| `tools/elf.py` | `OpenRAC/rac5-sm-decomp`, `tools/elf.py` | rewritten: the ELF structure, the symbol table and the function symbols, for the boot executable of this disc |
| `tools/rel.py` | `OpenRAC/rac5-sm-decomp`, `tools/rel.py` | adapted: the SNR2 module reader of this disc (the modules are under `BIN/`, named `FE.REL` and `LEVEL<n>.REL`), the catalogues and the target check |
| `tools/code_intervals.py` | `OpenRAC/rac5-sm-decomp`, `tools/snr2_assembly.py` | adapted: the derivation of the candidate code interval of a module from its jump relocations, without the assembler step; the catalogue is metadata only |
| `tools/function_inventory.py` | `OpenRAC/rac5-sm-decomp`, `tools/level_function_inventory.py` | adapted: the candidate entries and their bounded bodies, the retail symbol names, and a branch decoder checked against `rabbitizer` 1.16.2 (28 210 edges, no difference) |
| `tools/shortlist.py` | `OpenRAC/rac5-sm-decomp`, wave kit `w17/E0/shortlist.py` | adapted: the work queue of a wave, ranked by leverage (the number of placements that carry the same raw body) |
| `tools/r5900_assembly.py` | `OpenRAC/rac5-sm-decomp`, `tools/r5900_assembly.py` | adapted: the rendering of a code interval as R5900 assembly, with the two forms the SN assembler does not encode like the retail code (the accumulator vector instructions and the COP1 branches) written as raw words |
| `tools/assembly_baseline.py` | `OpenRAC/rac5-sm-decomp`, `tools/snr2_assembly.py` | adapted: the assembly baseline of the SNR2 modules -- render, assemble, link, compare with the retail interval -- and the metadata catalogue of the result |
| `tools/c_source_policy.py` | `OpenRAC/rac5-sm-decomp`, `tools/c_source_policy.py` | adapted: the rejection of inline assembly, of global assembly blocks, of register variables and of assembler directives, with the symbol-label exception of the upstream |
| `tools/versions.py`, `tools/version_check.py` | `OpenRAC/rac1-decomp`, `tools/versions.py`, `tools/version_check.py` | adapted: multi-version tracking table, dump, config extraction, check gates and cross-version comparison |
| `tools/gen_progress_report.py` | `OpenRAC/rac1-decomp` and `OpenRAC/rac5-sm-decomp`, `tools/gen_progress_report.py` | adapted: objdiff v2 progress report for ByteMatch, one unit per candidate function as in the rac5 report |
| `tools/function_units.py` | `OpenRAC/rac5-sm-decomp`, `tools/level_accepted_shapes.py`, `tools/zero_padding.py`; the function catalogue rules of `OpenRAC/rac1-decomp` and `OpenRAC/rac2-gc-decomp` | new tool: the candidate code cut into functions, fragments and zero padding, each level function identified across the modules by symbol and relocation-masked shape and counted once |
| `tools/level_names.py` | `OpenRAC/rac5-sm-decomp`, `tools/level_names.py` and `tools/level_source_layout.py` | adapted: the level names, source directories and module tags of this disc |
| `tools/data_in_c.py`, `tools/data_places.py`, `docs/contributing/data-in-c.md` | `OpenRAC/rac5-sm-decomp`, `tools/data_in_c.py`, `tools/data_places.py`, `docs/build/data-in-c.md` | adapted: the initialised data of this disc's programs, their retail symbols as names, and the pinned tools of this repository |
| `AGENTS.md` | `OpenRAC/rac5-sm-decomp`, `AGENTS.md` | the seven upstream rules, plus three rules added here (pure C evidence, authored form, one writer) and the rewritten wording |
| `docs/contributing/method.md`, `docs/contributing/evidence.md` | the method of `OpenRAC/rac2-gc-decomp` and `OpenRAC/rac5-sm-decomp` | rewritten for a platform-independent protocol |
| `docs/agents/prompt.md` | the wave briefs of `OpenRAC/rac5-sm-decomp` | rewritten as a platform-independent starter prompt |

Copyright (C) the OpenRAC contributors. This program is free software: you can
redistribute it and/or modify it under the terms of the GNU General Public
License as published by the Free Software Foundation, either version 3 of the
License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.

## Sources ported from rac5-sm-decomp

Size Matters and Secret Agent Clank are built on the same engine. Level
and boot sources whose header reads "Ported from OpenRAC/rac5-sm-decomp <path>" are
adapted from the accepted C of `OpenRAC/rac5-sm-decomp` (GPL-3.0). The
function there compiles to the same relocation-masked bytes. The adaptation
gives each source this game's symbol and local names, and its own proof at
every placement here. The copyright and licence of that project are retained.

Some level sources hold only a small inline function from an accepted source of
`OpenRAC/rac5-sm-decomp` (GPL-3.0). Their header names it: it "is adapted from
OpenRAC/rac5-sm-decomp <path>". The rest of the source was written for this
repository. The copyright and licence of that project are retained for these
functions.

The boot sources of the Sony library routines (`sce*`) are the C that
rac5-sm-decomp, rac2-decomp or rac1-decomp wrote for them by reverse
engineering. They hold no SDK source, header or sample. One of them,
`src/boot/func_00198F60.c` (`sceSifInitIopHeap`), carries code that
rac2-decomp took from the Forja project under the MIT licence. Its notice is
kept in the file.

The level bodies `sceGsSetDefClear.c`, `sceGsSetDefDBuff.c`,
`sceGsSetDefDBuffDc.c`, `sceGsSetDefDrawEnv.c` and `sceGsSetDefDrawEnv2.c` of
`src/levels/shared/` are adapted in the same way from the C that
rac5-sm-decomp wrote for these routines. They hold no SDK source, header or
sample.

The boot sources `src/boot/func_00176358.c`, `src/boot/func_00176368.c` and
`src/boot/func_00176378.c` follow `src/boot/snNotifyDebugger.c`,
`src/boot/snAllBreaksOut.c` and `src/boot/snAllBreaksIn.c` of
`OpenRAC/rac5-sm-decomp` (GPL-3.0), as their headers say.

## Sources adapted from rac3-decomp and rac4-decomp

The later games of the series link the same Sony, newlib and engine library
routines. Sources whose header names a file of `OpenRAC/rac3-decomp` or
`OpenRAC/rac4-decomp` are adapted from the C of that project (GPL-3.0). The
adaptation gives each source this game's names and its own proof here. The
copyright and licence of those projects are retained.

## GCC runtime library (libgcc)

These bodies of `src/levels/shared/` reproduce routines of GCC's runtime
library that the EE-GCC 2.9 toolchain linked into the game, and follow the
form of GCC's own sources: `fp-bit.c` (`dptofp.c`, `dptoli.c`, `dptoul.c`,
`fpadd.c`, `fpcmp.c`, `fpdiv.c`, `fpmul.c`, `fpsub.c` and `__negdf2.c`),
`libgcc2.c` (`__floatdisf.c`) and `crtstuff.c` (`__do_global_dtors.c`).
`__muldi3.c` (here and in `src/boot/`) is the `L_muldi3` module of
`libgcc2.c` with the parts of `longlong.h` it uses, including the `__mips__`
`umul_ppmm` primitive unchanged, as ported from `OpenRAC/rac5-sm-decomp`.
Each source serves every module that links the routine. Those GCC files are
Copyright Free Software Foundation, Inc., licensed under the GNU General
Public License version 2 or later with the libgcc linking exception; that
licence and its copyright are retained for the parts that come from them.

Five more bodies follow GCC sources under the same licence: `sitofp.c`
(`fp-bit.c`), `__sjpopnthrow.c` (`libgcc2.c`), `func_FE_0D7548.c`
(`execute_cfa_insn`), `__register_frame_info.c` and
`__register_frame_info_table.c` of `frame.c`.

The 64-bit division routines are modules of `libgcc2.c` with the parts of
`longlong.h` they use, under the same licence and with the `umul_ppmm`
primitive unchanged, as ported from `OpenRAC/rac5-sm-decomp`: `__udivdi3.c`
and `__umoddi3.c` in `src/levels/shared/`, and in `src/boot/`
`func_0019D260.c` (`__divdi3`), `func_0019DD10.c` (`__moddi3`),
`func_0019E380.c` (`__udivdi3`) and `func_0019E950.c` (`__umoddi3`).
`func_0019D950.c` (`__fixdfdi`) and `func_0019DAA0.c` (`__fixunssfdi`) follow
the conversion routines of the same file.

Further boot sources ported from `OpenRAC/rac5-sm-decomp` follow GCC runtime
sources under the same licence and keep its notice: `func_00113E28.c`
(`L__main`), `func_00113F50.c` (`L_exit`), `func_001160C8.c`,
`func_001160F0.c`, `func_001162F8.c`, `func_00116540.c` and `func_00116710.c`
(the exception handling of `libgcc2.c`), `func_00117CE8.c` (`find_fde` of
`frame.c`), `func_00117ED8.c` (`execute_cfa_insn` of `frame.c`),
`func_00115468.c` (`__fpcmp_parts_f` of `fp-bit.c`) and `func_00113F80.c`
(`pack_d` of `fp-bit.c`).

Boot sources ported from `OpenRAC/rac5-sm-decomp` follow the exception handling
of `libgcc2.c` (`L_eh`) under the same licence and keep its notice:
`func_00116180.c` (`__sjthrow`), `func_00116B58.c` (`__throw`) and
`func_00116D38.c` (`__rethrow`). `src/levels/shared/__sjthrow.c` does the same.
`src/boot/func_001171A8.c` follows `__cp_pop_exception` of GCC's
`cp/exception.cc`; `func_001172A0.cc` (`__check_eh_spec`), `func_00117458.cc`
(`__throw_bad_cast`) and `func_001174D8.cc` (`__throw_bad_typeid`) follow the
same file, and `func_00115858.cc` its `new2.cc` (`operator delete`).

More boot sources follow the same files under the same licence and keep the
notice: `func_00114BB8.c` (`__negdf2`), `func_00114E18.c` (`_fpadd_parts`),
`func_00115050.c` (`fpadd`), `func_001150A8.c` (`fpsub`), `func_00115110.c`
(`fpmul`), `func_00115308.c` (`fpdiv`), `func_00115580.c` (`fpcmp`),
`func_001155D0.c` (`sitofp`) and `func_00115688.c` (`fptosi`) of `fp-bit.c`;
`func_00118270.c` (`__register_frame_info`), `func_00118298.c`
(`__register_frame`), `func_001182F0.c` (`__register_frame_table`) and
`func_00118398.c` (`__deregister_frame`) of `frame.c`; `func_00116828.c`
(`throw_helper`) and `func_0019DC30.c` (`__floatdisf`) of `libgcc2.c`.

## newlib

These bodies of `src/boot/` follow the form of newlib's
`libc/stdlib/mprec.c`, which the boot executable links: `func_0018F920.c`
(`Bfree`), `func_0018FB98.c` (`hi0bits`) and `func_0018FC20.c` (`lo0bits`).
That file was written by David M. Gay (Copyright (c) 1991 by AT&T) and is
distributed with newlib under its permission notice, which applies to the
parts that come from it.

`src/boot/func_00186728.c` follows newlib's `libc/stdio/sprintf.c` and keeps
the Berkeley notice of the stdio sources.

Other boot sources follow newlib routines, and their header names the
upstream file. Among them are the math routines of `libm/math` and
`libm/common` (`e_log10.c`, `ef_acos.c`, `ef_atan2.c`, `ef_sqrt.c`,
`kf_cos.c`, `s_floor.c`, `sf_cos.c`, `sf_sin.c`, `sf_tan.c`,
`sf_copysign.c` and their kin) and the stdio helpers of `libc/stdio`. Each
upstream file's own notice applies to the parts that come from it. The math
routines come from fdlibm, whose notice is:

```text
Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.

Developed at SunPro, a Sun Microsystems, Inc. business.
Permission to use, copy, modify, and distribute this
software is freely granted, provided that this notice
is preserved.
```

The level bodies `__ieee754_acos.c`, `__ieee754_exp.c`, `__ieee754_rem_pio2.c`,
`__kernel_cos.c`, `__kernel_sin.c`, `__kernel_rem_pio2.c`, `acos.c` and `exp.c`
of `src/levels/shared/` follow the double-precision routines of newlib's
`libm/math`, under the same fdlibm notice.

The level bodies `__ieee754_acosf.c`, `__ieee754_asinf.c`, `__ieee754_atan2f.c`,
`__ieee754_expf.c`, `__ieee754_fmodf.c`, `__ieee754_rem_pio2f.c`,
`__ieee754_sqrtf.c`, `__kernel_cosf.c`, `__kernel_sinf.c`, `__kernel_tanf.c`,
`__kernel_rem_pio2f.c`, `acosf.c`, `asinf.c`, `atan2f.c`, `atanf.c`, `expf.c`,
`floorf.c`, `fmodf.c` and `sqrtf.c` of `src/levels/shared/` follow the
single-precision routines of newlib's `libm/math` (`ef_*.c`, `kf_*.c`,
`sf_*.c` and `wf_*.c`), under the same fdlibm notice.

The boot bodies `func_0017B708.c` (`wf_sqrt.c`), `func_0017C170.c`
(`ef_asin.c`), `func_0017C7F8.c` (`ef_exp.c`), `func_0017CAB0.c` (`ef_log.c`),
`func_0017CDD8.c` (`ef_pow.c`), `func_0017AF40.c` (`wf_exp.c`),
`func_0017B0B8.c` (`wf_log.c`), `func_0017B200.c` (`wf_pow.c`) and
`func_0017FF48.c` (`sf_atan.c`) of `src/boot/` follow the single-precision
routines of newlib's `libm/math`, `func_0017DDD0.c` its `k_rem_pio2.c` and
`func_0017FD90.c` its `libm/common/s_scalbn.c`, under the same fdlibm notice.

More boot bodies follow newlib, as ported from `OpenRAC/rac5-sm-decomp`. They
are adapted to the game and are not unchanged vendor files; each keeps the
notice of its upstream file:

- `libc/stdio`: `func_001855E0.c` (`fflush.c`), `func_001858A0.c`
  and `func_001856F0.c` (`findfp.c`), `func_00186368.c` (`printf.c`),
  `func_00185B00.c` (`fread.c`), `func_00186130.c` (`fwalk.c`),
  `func_00186250.c` (`makebuf.c`), `func_001869B8.c` (`vfscanf.c`) and
  `func_0018B6F0.c` (`vfprintf.c`); `libc/stdlib`: `func_00187690.c`
  (`atexit.c`) and `func_0018DB48.c` (`strtol.c`). Copyright (c) 1990 The
  Regents of the University of California.
- `libc/stdlib/mprec.c`: `func_0018FA60.c` (`s2b`), by David M. Gay
  (Copyright (c) 1991 by AT&T).
- `libc/stdlib/strtod.c`: `func_001895C8.c` (`strtod`) and `func_001895F8.c`
  (its float wrapper), by the same author under the same notice. The body
  of the conversion is `func_001886D0.c`, adapted from `OpenRAC/rac4-decomp`.
- `libc/reent`: `func_0018EEF0.c` (`closer.c`), `func_0018EF48.c`
  (`fstatr.c`) and `func_0018F0C8.c` (`sbrkr.c`).
- `libc/stdlib/mbtowc_r.c`: `func_00187870.c`.
- `libc/stdlib/qsort.c`: `func_00187C50.c`, as ported in `OpenRAC/rac4-decomp`.
  Copyright (c) 1992, 1993 The Regents of the University of California.

These boot bodies were written from knowledge of the library, not ported, and
keep the notice of the upstream file they follow:

- `libc/stdio`: `func_00185528.c` (`fclose.c`), `func_00185748.c` and
  `func_001857C0.c` (`findfp.c`), `func_00185930.c` (`fopen.c`),
  `func_00186028.c` (`ftell.c`), `func_001861C8.c` (`fwrite.c`),
  `func_00186318.c` (`printf.c`), `func_00186458.c` (`puts.c`),
  `func_00186480.c` (`refill.c`), `func_001866B0.c` (`sprintf.c`),
  `func_001874C8.c` (`__sccl` of `vfscanf.c`) and `func_0018F230.c`
  (`fvwrite.c`). Copyright (c) 1990 The Regents of the University of
  California.
- `libc/stdlib/mprec.c`: `func_00190810.c` (`_mprec_log10`), by David M. Gay
  (Copyright (c) 1991 by AT&T).
- `libc/locale/locale.c`: `func_0018DDD0.c` (`_setlocale_r`).

`src/boot/func_0018F188.c` (`__sflags`) follows the text of newlib's
`libc/stdio/flags.c` and keeps its notice. Copyright (c) 1990 Regents of the
University of California.

`func_0017A7B8.c` (`s_cos.c`) and `func_0018E730.c` (`e_log.c`) of `src/boot/`
follow newlib's `libm/math` under the fdlibm notice above.

## zlib

The level modules link zlib 1.2.3. The bodies of `src/levels/shared/` whose
header names zlib follow its public source: `inflate.c`, `inflate_fast.c`, `inflate_table.c`,
`inflateCopy.c`, `inflateInit_.c`, `inflateInit2_.c`, `inflatePrime.c`,
`inflateSetDictionary.c`, `inflateSync.c`, `inflateSyncPoint.c`,
`inflateEnd.c`, `inflateReset.c`, `adler32.c`, `adler32_combine.c`, `crc32.c`,
`crc32_combine.c`, `func_FE_0C2060.c` (crc32), `func_FE_0C2968.c`
(`gf2_matrix_times`), `func_FE_0C2D48.c` (`fixedtables`), `func_FE_0C2D78.c`
(`updatewindow`) and `func_FE_0C4A80.c` (`syncsearch`). They are altered
versions: each was rewritten as one self-contained function to match the game.
zlib is Copyright (C) 1995-2005 Jean-loup Gailly and Mark Adler, and its notice
is:

```text
This software is provided 'as-is', without any express or implied
warranty.  In no event will the authors be held liable for any damages
arising from the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not
   claim that you wrote the original software. If you use this software
   in a product, an acknowledgment in the product documentation would be
   appreciated but is not required.
2. Altered source versions must be plainly marked as such, and must not be
   misrepresented as being the original software.
3. This notice may not be removed or altered from any source distribution.
```

`src/levels/shared/OpenCurFile__19ApeZipDirectoryNode.c` follows
`unzOpenCurrentFile` of minizip 1.01e, which comes with zlib 1.2.3. It is an
altered version, rewritten for the classes of the game. minizip is Copyright
(C) 1998-2005 Gilles Vollant, under the same conditions as zlib.

## dlmalloc

The bodies of `src/levels/shared/` whose header names dlmalloc or Doug Lea's
malloc (`dl_mspace_malloc.c`, `dl_mspace_free.c`, `func_FE_0A9B20.c`,
`dl_mspace_calloc.c`, `dl_mspace_independent_calloc.c`, `dl_mspace_realloc.c`,
`func_FE_0A9F08.c`, `func_FE_0AA820.c`, `func_FE_0AA898.c`, `func_FE_0AAEC8.c`,
`func_FE_0AB238.c`, `func_FE_0AB410.c`, `func_FE_0AB650.c`,
`func_L01_2017E8.c` and `destroy_mspace__17ApePs2MemHeapCodePv.c`), and
`src/levels/frontend/func_FE_0A9CC8.c`, follow version 2.8 of that allocator, which its author
released to the public domain.

These bodies of `src/boot/` follow the same version: `func_0015D730.c`
(`init_mparams`), `func_0015E1D8.c` (`sys_trim`), `func_0015E268.c`
(`tmalloc_large`), `func_0015E830.c` (`tmalloc_small`), `func_0015EB40.c`
(`internal_realloc`), `func_0015ED10.c` (`internal_memalign`),
`func_0015EF50.c` (`ialloc`), `func_0015F168.c` (`init_user_mstate`),
`func_0015F2A8.c` (`mspace_malloc`), `func_0015F620.c` (`mspace_free`),
`func_0015FD90.c` (`create_mspace_with_base`), `func_0015FE10.c`
(`mspace_calloc`), `func_0015FE98.c` (`mspace_realloc`), `func_0015FEE8.c` and
`func_0015FF10.c` (`mspace_independent_calloc` and
`mspace_independent_comalloc`), `func_0015FF30.c` (`mspace_trim`),
`func_0015FF98.c` (`mspace_mallinfo`), `func_0015FFC0.c` (`mspace_mallopt`),
`func_0015D7B8.c` (`internal_mallinfo`), `func_0015D980.c` (`prepend_alloc`)
and `func_0015DE50.c` (`add_segment`).

The boot bodies `func_0018C5F8.c` (`malloc_extend_top`), `func_0018C860.c`
(`malloc`), `func_0018CF90.c` (`free`), `func_0018D3F8.c` (`realloc`) and
`func_00190880.c` (`calloc`) follow version 2.6.4 as in newlib's `libc/stdlib/mallocr.c`, which its author also
released to the public domain.

## C++ standard template library

The sort and heap bodies of `src/levels/shared/` whose symbols are instances of
the library templates (`__adjust_heap__H…`, `__final_insertion_sort__H…`,
`__insertion_sort__H…`, `__introsort_loop__H…`, `__make_heap__H…`,
`__partial_sort__H…`, `__push_heap__H…`, `__unguarded_…__H…` and
`sort_heap__H…`) follow the algorithms of `stl_algo.h` and `stl_heap.h`, which
GCC 2.95 ships. They are C written for these instances, not copies of the
headers. The notice of those files is:

> Copyright (c) 1994
> Hewlett-Packard Company
>
> Permission to use, copy, modify, distribute and sell this software
> and its documentation for any purpose is hereby granted without fee,
> provided that the above copyright notice appear in all copies and
> that both that copyright notice and this permission notice appear
> in supporting documentation.  Hewlett-Packard Company makes no
> representations about the suitability of this software for any
> purpose.  It is provided "as is" without express or implied warranty.
>
> Copyright (c) 1996
> Silicon Graphics Computer Systems, Inc.
>
> Permission to use, copy, modify, distribute and sell this software
> and its documentation for any purpose is hereby granted without fee,
> provided that the above copyright notice appear in all copies and
> that both that copyright notice and this permission notice appear
> in supporting documentation.  Silicon Graphics makes no
> representations about the suitability of this software for any
> purpose.  It is provided "as is" without express or implied warranty.

## DDS Library

`src/levels/shared/func_FE_089070.c` (`DDSGetColorBlockColors`) and
`src/levels/shared/func_FE_089448.c` (`DDSDecodeAlpha3BitLinear`) follow
`libs/ddslib/ddslib.c` of GtkRadiant, which is based on code from Nvidia's DDS
example. Its notice is:

> Copyright (c) 2003 Randy Reddig
> All rights reserved.
>
> Redistribution and use in source and binary forms, with or without modification,
> are permitted provided that the following conditions are met:
>
> Redistributions of source code must retain the above copyright notice, this list
> of conditions and the following disclaimer.
>
> Redistributions in binary form must reproduce the above copyright notice, this
> list of conditions and the following disclaimer in the documentation and/or
> other materials provided with the distribution.
>
> Neither the names of the copyright holders nor the names of its contributors may
> be used to endorse or promote products derived from this software without
> specific prior written permission.
>
> THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
> ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
> WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
> DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR
> ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
> (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
> LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
> ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
> (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
> SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

## Takuya Ooura FFT package

The boot bodies `func_0012E190.c` (`bitrv2`), `func_0012E480.c`
(`bitrv2conj`), `func_00131E68.c` (`rftfsub`), `func_00131F38.c` (`rftbsub`)
and `func_00132690.c` (`dctsub`) have the structure of the routines of those names in the public
[FFT package](https://www.kurims.kyoto-u.ac.jp/~ooura/fft.html) of Takuya
Ooura; the transforms from `func_001308E8.c` to `func_001324C0.c` appear to
belong to it too. They are ported from the single-precision reconstructions of
`OpenRAC/rac5-sm-decomp` and are altered versions, not the original package.
The package is copyright Takuya Ooura, 1996-2001. It permits use, copying,
modification and distribution for any purpose without a fee and requests a
reference to the package for modified versions.

## Lombyte

Sources whose header names [Lombyte](https://github.com/lombyte-project/Lombyte)
are adapted from the C of that project, some of them through rac1-decomp,
rac2-decomp and rac5-sm-decomp. `src/boot/func_00194270.c` is one. Lombyte is
under the MIT License, Copyright (c) 2026 Mateusz Kłysz:

```text
Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## Not included

No source, header, sample or tool from any proprietary SDK is included here,
and no leaked or NDA source is used. The game, its assets and any proprietary
toolchain are not part of this repository; see `LEGAL.md`.
