/* func_00114BB8 -- 56 bytes.
 *
 * A function of the boot executable at 0x00114BB8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Negates a double precision number in software (__negdf2): unpacks it, flips
 * the sign and packs it again. From fp-bit.c of GCC 2.95, built for double
 * precision; its notice follows.
 */

/* This is a software floating point library which can be used instead of
 the floating point routines in libgcc1.c for targets without hardware
 floating point.
 Copyright (C) 1994, 1995, 1996, 1997, 1998 Free Software Foundation, Inc.

This file is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 2, or (at your option) any
later version.

In addition to the permissions in the GNU General Public License, the
Free Software Foundation gives you unlimited permission to link the
compiled version of this file with other programs, and to distribute
those programs without any restriction coming from the use of this
file. (The General Public License restrictions do apply in other
respects; for example, they cover modification of the file, and
distribution when not linked into another program.)

This file is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; see the file COPYING. If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA. */

/* As a special exception, if you link this library with other files,
 some of which are compiled with GCC, to produce an executable,
 this library does not by itself cause the resulting executable
 to be covered by the GNU General Public License.
 This exception does not however invalidate any other reasons why
 the executable file might be covered by the GNU General Public License. */

/* This implements IEEE 754 format arithmetic, but does not provide a
 mechanism for setting the rounding mode, or for generating or handling
 exceptions.

 The original code by Steve Chamberlain, hacked by Mark Eichin and Jim
 Wilson, all of Cygnus Support. */

typedef unsigned int USItype __attribute__ ((mode (SI)));

typedef unsigned int UDItype __attribute__ ((mode (DI)));
typedef float DFtype __attribute__ ((mode (DF)));

typedef UDItype fractype;
typedef USItype halffractype;
typedef DFtype FLO_type;

typedef enum
{
  CLASS_SNAN,
  CLASS_QNAN,
  CLASS_ZERO,
  CLASS_NUMBER,
  CLASS_INFINITY
} fp_class_type;

typedef struct
{
  fp_class_type class;
  unsigned int sign;
  int normal_exp;

  union
    {
      fractype ll;
      halffractype l[2];
    } fraction;
} fp_number_type;

typedef union
{
  FLO_type value;
  fractype value_raw;
}
FLO_union_type;

extern FLO_type func_00113F80 (fp_number_type *);
extern void func_001140B0 (FLO_union_type *, fp_number_type *);

static __inline__ void
flip_sign (fp_number_type *x)
{
  x->sign = !x->sign;
}

FLO_type
func_00114BB8 (FLO_type arg_a)
{
  fp_number_type a;

  func_001140B0 ((FLO_union_type *) & arg_a, &a);
  flip_sign (&a);
  return func_00113F80 (&a);
}
