/* func_00116710 -- 124 bytes.
 *
 * A function of the boot executable at 0x00116710; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies a saved register from one unwind context to another and returns the
 * copy result. The register number selects a width of 16, 4 or 8 bytes.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_1E977E8.c.
 */

/* Follows copy_reg of libgcc2.c in the public GCC runtime source
 * (GPL-2.0-or-later with the linking exception below). */

/* More subroutines needed by GCC output code on some machines.  */
/* Compile this one with gcc.  */
/* Copyright (C) 1989, 92-98, 1999 Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */

extern void *func_00116688(int, void *, int);
extern void *func_00184704(void *, const void *, unsigned int);

void *func_00116710(int mode, void *first, void *second)
{
    void *source = func_00116688(mode, first, 0);
    void *target = func_00116688(mode, second, 0);
    int length;
    if (mode >= 31) {
        if (mode < 64) length = 4;
        else length = 8;
    } else length = 16;
    return func_00184704(target, source, length);
}
