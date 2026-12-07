/* Adapted from OpenRAC/rac3-decomp b3dc80785e74, src/boot_elf/core/libgcc/dp-bit.c. */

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



#define FLOAT_BIT_ORDER_MISMATCH
#define NO_DENORMALS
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
#define FRACHIGH 0x8000000000000000LL
#define FRACHIGH2 0xc000000000000000LL
#define LSHIFT(a) { a = (a & 1) | (a >> 1); }
#define NORMAL_EXPMIN (1 - EXPBIAS)
#define IMPLICIT_1 (1LL << (FRACBITS + NGARDS))
#define IMPLICIT_2 (1LL << (FRACBITS + 1 + NGARDS))

typedef unsigned long long fractype;
typedef long long intfrac;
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

extern fp_number_type D_002886B8;

static inline fp_number_type *nan(void) { return &D_002886B8; }
static inline int isnan(fp_number_type *x) { return x->class == CLASS_SNAN || x->class == CLASS_QNAN; }
static inline int isinf(fp_number_type *x) { return x->class == CLASS_INFINITY; }
static inline int iszero(fp_number_type *x) { return x->class == CLASS_ZERO; }

#define pack_d func_00113F80
#define unpack_d func_001140B0
#define _fpadd_parts func_00114150

extern FLO_type pack_d(fp_number_type *);

extern void unpack_d(FLO_union_type *, fp_number_type *);
extern fp_number_type *_fpadd_parts(fp_number_type *, fp_number_type *, fp_number_type *);

/* sub (dpsub) */
FLO_type func_001143E8 (FLO_type arg_a, FLO_type arg_b)
{
  fp_number_type a;
  fp_number_type b;
  fp_number_type tmp;
  fp_number_type *res;

  unpack_d ((FLO_union_type *) & arg_a, &a);
  unpack_d ((FLO_union_type *) & arg_b, &b);

  b.sign ^= 1;

  res = _fpadd_parts (&a, &b, &tmp);

  return pack_d (res);
}
