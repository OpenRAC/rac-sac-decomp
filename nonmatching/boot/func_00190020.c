/* SCUS_976.23 0x00190020, ProDG 2.95.2 + span5 assembler (-G0):-O2 -G0.
 * First differing byte at 0x00190024 (340 bytes linked).
 * The Size Matters source uses ProDG 2.95.3. Retry with that pinned
 * compiler before altering the source to compensate for code generation.
 */

/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/_lshift.c
 */

/* 0x01ECFF60 -- newlib mprec Bigint left shift by k bits (func_00190020): allocates a larger Bigint when needed, shifts the words and frees the source. Ported from OpenRAC/rac4-decomp src/core/0011FB80.c (func_0011FB80). */
/* Matching reconstruction; public algorithm reference: newlib/libc/stdlib/mprec.c
 * newlib 8a0efa53e44919bcf5ccb1d3353618a82afdf8bc.
 * Original notice retained below; this is not an unchanged vendor file. */
/****************************************************************
 *
 * The author of this software is David M. Gay.
 *
 * Copyright (c) 1991 by AT&T.
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose without fee is hereby granted, provided that this entire notice
 * is included in all copies of any software which is or includes a copy
 * or modification of this software and in all copies of the supporting
 * documentation for such software.
 *
 * THIS SOFTWARE IS BEING PROVIDED "AS IS", WITHOUT ANY EXPRESS OR IMPLIED
 * WARRANTY.  IN PARTICULAR, NEITHER THE AUTHOR NOR AT&T MAKES ANY
 * REPRESENTATION OR WARRANTY OF ANY KIND CONCERNING THE MERCHANTABILITY
 * OF THIS SOFTWARE OR ITS FITNESS FOR ANY PARTICULAR PURPOSE.
 *
 ***************************************************************/
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;


typedef struct Bigint {
    struct Bigint *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint;

extern Bigint *func_0018F878(s32, s32);
extern void func_0018F920(s32, Bigint *);

Bigint *func_00190020(s32 arg0, Bigint *b, s32 k) {
    s32 i;
    s32 k1;
    s32 n;
    s32 n1;
    Bigint *b1;
    u32 *x;
    u32 *x1;
    u32 *xe;
    u32 z;

    n = k >> 5;
    k1 = b->k;
    n1 = n + b->wds + 1;
    for (i = b->maxwds; n1 > i; i <<= 1) {
        k1++;
    }
    b1 = func_0018F878(arg0, k1);
    x1 = b1->x;
    for (i = 0; i < n; i++) {
        *x1++ = 0;
    }
    x = b->x;
    xe = x + b->wds;
    if ((k &= 0x1F) != 0) {
        k1 = 32 - k;
        z = 0;
        do {
            *x1++ = *x << k | z;
            z = *x++ >> k1;
        } while (x < xe);
        if ((*x1 = z) != 0) {
            ++n1;
        }
    } else {
        do {
            *x1++ = *x++;
        } while (x < xe);
    }
    b1->wds = n1 - 1;
    func_0018F920(arg0, b);
    return b1;
}
