/* func_0019DC30 -- 224 bytes.
 *
 * A function of the boot executable at 0x0019DC30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Signed 64-bit integer to single precision: the __floatdisf routine of the
 * compiler's runtime library. The value goes through double precision; bits
 * that a double cannot hold are first folded into one sticky bit, so that
 * the result is not rounded twice. The mantissa sizes, which the library
 * takes from float.h, are written out here. The body is the same as in
 * src/levels/shared/__floatdisf.c.
 */

/* libgcc2.c (GCC 2.9 ee), adapted without headers.
 Source: https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/libgcc2.c */

typedef int SItype __attribute__ ((mode (SI)));
typedef int DItype __attribute__ ((mode (DI)));
typedef unsigned int USItype __attribute__ ((mode (SI)));
typedef unsigned int UDItype __attribute__ ((mode (DI)));
typedef float SFtype __attribute__ ((mode (SF)));
typedef float DFtype __attribute__ ((mode (DF)));

typedef union
{
  struct
    {
      SItype low, high;
    } s;
  DItype ll;
} DIunion;

#define WORD_SIZE (sizeof (SItype) * 8)
#define HIGH_WORD_COEFF (((UDItype) 1) << WORD_SIZE)
#define HIGH_HALFWORD_COEFF (((UDItype) 1) << (WORD_SIZE / 2))

#define DI_SIZE (sizeof (DItype) * 8)
#define DF_SIZE 53
#define SF_SIZE 24
#define REP_BIT ((USItype) 1 << (DI_SIZE - DF_SIZE))

SFtype
func_0019DC30 (DItype u)
{
  DFtype f;

  if (DF_SIZE < DI_SIZE
      && DF_SIZE > (DI_SIZE - DF_SIZE + SF_SIZE))
    {
      if (! (- ((DItype) 1 << DF_SIZE) < u
	     && u < ((DItype) 1 << DF_SIZE)))
	{
	  if ((USItype) u & (REP_BIT - 1))
	    u |= REP_BIT;
	}
    }
  f = (SItype) (u >> WORD_SIZE);
  f *= HIGH_HALFWORD_COEFF;
  f *= HIGH_HALFWORD_COEFF;
  f += (USItype) (u & (HIGH_WORD_COEFF - 1));

  return (SFtype) f;
}

/* Adapted from public GNU GCC 2.95.3 libgcc2.c; full upstream source: https://github.com/gcc-mirror/gcc/blob/7f236610e99c7a11fb18f056b6446b3c7c40979c/gcc/libgcc2.c
 * FSF copyright, GPL-2.0-or-later terms and the original linking exception follow. */

/* More subroutines needed by GCC output code on some machines. */
/* Compile this one with gcc. */
/* Copyright (C) 1989, 92-98, 1999 Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING. If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA. */

/* As a special exception, if you link this library with other files,
 some of which are compiled with GCC, to produce an executable,
 this library does not by itself cause the resulting executable
 to be covered by the GNU General Public License.
 This exception does not however invalidate any other reasons why
 the executable file might be covered by the GNU General Public License. */
