/* func_0019DAA0 -- 244 bytes.
 *
 * A function of the boot executable at 0x0019DAA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a float to an unsigned 64-bit integer: widens it to a double, then
 * converts the high and the low 32 bits one after the other. Negative values
 * give 0. This is libgcc's __fixunssfdi, with the double operations written as
 * calls of this executable's routines. The conversion of the high part back to a
 * double, which upstream leaves to the compiler, is written out: a value with
 * the top bit set is halved, converted and doubled.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/__fixunsdfdi_LEVEL_01.c.
 */

/* Adapted from public GNU GCC 2.95.3 libgcc2.c; full upstream source: https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/libgcc2.c
 * FSF copyright, GPL-2.0-or-later terms and the original linking exception follow. */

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

typedef unsigned long long u64;

extern double func_00115818(float a);
extern int func_00114978(double a, double b);
extern double func_00114450(double a, double b);
extern unsigned int func_00114B18(double a);
extern double func_0019DB98(u64 a);
extern double func_00114390(double a, double b);
extern double func_001143E8(double a, double b);

u64 func_0019DAA0(float value)
{
    double a = func_00115818(value);
    u64 v;
    double b;
    double d;

    if (func_00114978(a, 0.0) < 0)
        return 0;
    b = func_00114450(a, 2.3283064365386963e-10);
    v = (u64)func_00114B18(b) << 32;
    if ((long long)v >= 0) {
        d = func_0019DB98(v);
    } else {
        d = func_0019DB98((v & 1) | (v >> 1));
        d = func_00114390(d, d);
    }
    a = func_001143E8(a, d);
    if (func_00114978(a, 0.0) < 0)
        v -= func_00114B18(func_001143E8(0.0, a));
    else
        v += func_00114B18(a);
    return v;
}
