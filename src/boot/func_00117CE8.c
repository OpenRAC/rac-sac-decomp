/* func_00117CE8 -- 228 bytes.
 *
 * A function of the boot executable at 0x00117CE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the frame record that covers a code address. Looks up the registered
 * object whose range holds the address, building its sorted index on first
 * use, then runs a binary search. Returns null when no object or record covers
 * it.
 *
 * The mutex calls of this single-thread runtime return 0 and do nothing.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E98D60.c.
 */

/* Follows find_fde of frame.c in the public GCC runtime source
 * (GPL-2.0-or-later with the linking exception below). */

/* Subroutines needed for unwinding stack frames for exception handling.  */
/* Compile this one with gcc.  */
/* Copyright (C) 1997, 1998, 2000 Free Software Foundation, Inc.
   Contributed by Jason Merrill <jason@cygnus.com>.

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

struct dwarf_fde {
    unsigned int length;
    int CIE_delta;
    void *pc_begin;
    unsigned int pc_range;
};

typedef struct dwarf_fde fde;

struct object {
    void *pc_begin;
    void *pc_end;
    struct dwarf_fde *fde_begin;
    struct dwarf_fde **fde_array;
    unsigned int count;
    struct object *next;
};

typedef int __gthread_mutex_t;

static __inline__ int __gthread_mutex_lock(__gthread_mutex_t *mutex __attribute__ ((__unused__))) {
    return 0;
}

static __inline__ int __gthread_mutex_unlock(__gthread_mutex_t *mutex __attribute__ ((__unused__))) {
    return 0;
}

extern __gthread_mutex_t object_mutex;

extern struct object *D_00288700;
extern void func_00117BA8(struct object *);

fde *func_00117CE8(void *pc) {
    struct object *ob;
    unsigned int lo, hi;

    __gthread_mutex_lock(&object_mutex);

    for (ob = D_00288700; ob; ob = ob->next) {
        if (ob->pc_begin == 0)
            func_00117BA8(ob);
        if (pc >= ob->pc_begin && pc < ob->pc_end)
            break;
    }

    __gthread_mutex_unlock(&object_mutex);

    if (ob == 0)
        return 0;

    /* Standard binary search algorithm.  */
    for (lo = 0, hi = ob->count; lo < hi;) {
        unsigned int i = (lo + hi) / 2;
        fde *f = ob->fde_array[i];

        if (pc < f->pc_begin)
            hi = i;
        else if (pc >= f->pc_begin + f->pc_range)
            lo = i + 1;
        else
            return f;
    }

    return 0;
}
