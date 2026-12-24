/* func_00113F80 -- 300 bytes.
 *
 * A function of the boot executable at 0x00113F80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Packs an unpacked double (class, sign, exponent, fraction) into the 64-bit
 * format: rounds the fraction, handles overflow, underflow, infinity and NaN.
 * This is pack_d of the GCC runtime, whose notice follows.
 */

/* GCC 2.95.2 gcc/config/fp-bit.c:
   Copyright (C) 1994, 1995, 1996, 1997, 1998 Free Software Foundation, Inc.

This file is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 2, or (at your option) any
later version.

In addition to the permissions in the GNU General Public License, the
Free Software Foundation gives you unlimited permission to link the
compiled version of this file with other programs, and to distribute
those programs without any restriction coming from the use of this
file.  (The General Public License restrictions do apply in other
respects; for example, they cover modification of the file, and
distribution when not linked into another program.)

This file is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */

#define NGARDS 8L
#define GARDROUND 0x7f
#define GARDMASK 0xff
#define GARDMSB 0x80
#define EXPBITS 11
#define EXPBIAS 1023
#define FRACBITS 52
#define EXPMAX 0x7ff
#define QUIET_NAN 0x8000000000000LL
#define FRAC_NBITS 64
#define NORMAL_EXPMIN (1 - EXPBIAS)
#define IMPLICIT_2 (1LL << (FRACBITS + 1 + NGARDS))

typedef unsigned long long fractype;
typedef double FLO_type;

typedef enum {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} fp_class_type;

typedef struct {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union {
        fractype ll;
        unsigned int l[2];
    } fraction;
} fp_number_type;

typedef union {
    FLO_type value;
    fractype value_raw;
    unsigned int words[2];
    struct {
        fractype fraction:FRACBITS __attribute__ ((packed));
        unsigned int exp:EXPBITS __attribute__ ((packed));
        unsigned int sign:1 __attribute__ ((packed));
    } bits;
} FLO_union_type;

static inline int isnan(fp_number_type *x) { return x->class == CLASS_SNAN || x->class == CLASS_QNAN; }
static inline int isinf(fp_number_type *x) { return x->class == CLASS_INFINITY; }
static inline int iszero(fp_number_type *x) { return x->class == CLASS_ZERO; }

FLO_type func_00113F80 (fp_number_type * src)
{
  FLO_union_type dst;
  fractype fraction = src->fraction.ll;
  int sign = src->sign;
  int exp = 0;

  if (isnan (src))
    {
      exp = EXPMAX;
      fraction |= QUIET_NAN;
    }
  else if (isinf (src))
    {
      exp = EXPMAX;
      fraction = 0;
    }
  else if (iszero (src))
    {
      exp = 0;
      fraction = 0;
    }
  else if (fraction == 0)
    {
      exp = 0;
    }
  else
    {
      if (src->normal_exp < NORMAL_EXPMIN)
        {
          /* The exponent is too small for a normal number: shift the
             fraction down to a denormal one.  */
          int shift = NORMAL_EXPMIN - src->normal_exp;

          exp = 0;

          if (shift > FRAC_NBITS - NGARDS)
            {
              fraction = 0;
            }
          else
            {
              fraction >>= shift;
            }
          fraction >>= NGARDS;
        }
      else if (src->normal_exp > EXPBIAS)
        {
          exp = EXPMAX;
          fraction = 0;
        }
      else
        {
          exp = src->normal_exp + EXPBIAS;
          /* Round half to even on the guard bits.  */
          if ((fraction & GARDMASK) == GARDMSB)
            {
              if (fraction & (1 << NGARDS))
                fraction += GARDROUND + 1;
            }
          else
            {
              fraction += GARDROUND;
            }
          if (fraction >= IMPLICIT_2)
            {
              fraction >>= 1;
              exp += 1;
            }
          fraction >>= NGARDS;
        }
    }

  dst.bits.fraction = fraction;
  dst.bits.exp = exp;
  dst.bits.sign = sign;
  return dst.value;
}
