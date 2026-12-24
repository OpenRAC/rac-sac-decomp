/* func_001162F8 -- 280 bytes.
 *
 * A function of the boot executable at 0x001162F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Removes the innermost dynamic exception handler after running its pending
 * cleanups, then throws the active exception again. It never returns.
 *
 * The else branch of the setjmp test, which ends the program when a cleanup
 * throws, leaves no instructions in the retail code.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__sjpopnthrow.c.
 */

/* Follows __sjpopnthrow of libgcc2.c in the public GCC runtime source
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

typedef struct eh_context {
    void *handler_label;
    void **dynamic_handler_chain;
    void *info;
    void *table_index;
} eh_context;

extern void *(*D_001B1E94)(void);
extern void func_00115FC0(void);
extern void func_00116180(void) __attribute__((noreturn));

void func_001162F8(void) {
    eh_context *eh = (*D_001B1E94)();
    void ***dhc = &eh->dynamic_handler_chain;
    void (*func)(void *, int);
    void *arg;
    void ***cleanup;

    cleanup = (void ***)&(*dhc)[1];

    if (cleanup[0]) {
        double store[200];
        void **buf = (void **)store;
        buf[1] = 0;
        buf[0] = (*dhc);

        if (!__builtin_setjmp(&buf[2])) {
            *dhc = buf;
            while (cleanup[0]) {
                func = (void (*)(void *, int))cleanup[0][1];
                arg = (void *)cleanup[0][2];

                cleanup[0] = (void **)cleanup[0][0];

                (*func)(arg, 2);
            }
            *dhc = buf[0];
        } else {
            func_00115FC0();
        }
    }

    *dhc = (void **)(*dhc)[0];

    func_00116180();
}
