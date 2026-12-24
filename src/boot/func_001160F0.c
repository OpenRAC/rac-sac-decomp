/* func_001160F0 -- 104 bytes.
 *
 * A function of the boot executable at 0x001160F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the one static exception context of the program. The first call
 * clears it and points its dynamic handler chain at the static first link.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E971C8.c.
 */

/* Follows eh_context_static of libgcc2.c in the public GCC runtime source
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

struct EhContext {
    void *handler_label;
    void **dynamic_handler_chain;
    void *info;
    void *table_index;
};

extern struct EhContext D_002886E0;
extern int D_002886F0;
extern void *D_002886F8[2];
extern void *func_001848AC(void *destination, int value, unsigned int size);

struct EhContext *func_001160F0(void)
{
    if (!D_002886F0) {
        D_002886F0 = 1;
        func_001848AC(&D_002886E0, 0, sizeof(D_002886E0));
        D_002886E0.dynamic_handler_chain = D_002886F8;
    }
    return &D_002886E0;
}
