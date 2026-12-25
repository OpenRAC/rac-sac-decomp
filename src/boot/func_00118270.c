/* func_00118270 -- 40 bytes.
 *
 * A function of the boot executable at 0x00118270; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Registers the frame description table of a module: fills the caller's record
 * with the start of the table and puts it at the head of the list of records.
 */

/* Follows __register_frame_info of frame.c in the public GCC runtime source
 * (GPL-2.0-or-later with the linking exception below). */

/* Copyright (C) 1997, 1998 Free Software Foundation, Inc.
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

struct object {
    void *pc_begin;
    void *pc_end;
    void *fde_begin;
    void *fde_array;
    unsigned int count;
    struct object *next;
};

extern struct object *D_00288700;

void func_00118270(void *begin, struct object *ob)
{
    ob->fde_begin = begin;
    ob->pc_begin = ob->pc_end = 0;
    ob->fde_array = 0;
    ob->count = 0;
    ob->next = D_00288700;
    D_00288700 = ob;
}
