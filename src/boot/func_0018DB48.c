/* func_0018DB48 -- 556 bytes.
 *
 * A function of the boot executable at 0x0018DB48; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a string to a 64-bit integer in the given base, or in the base
 * its prefix selects when the base is 0. It stores the end of the number
 * through endptr, and on overflow returns the nearest limit and sets the
 * error number of the reentrancy context to 34. It follows newlib
 * libc/stdlib/strtol.c, whose notice stands below.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_strtol_r.c.
 */

/*
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms are permitted
 * provided that the above copyright notice and this paragraph are
 * duplicated in all such forms and that any documentation,
 * advertising materials, and other materials related to such
 * distribution and use acknowledge that the software was developed
 * by the University of California, Berkeley.  The name of the
 * University may not be used to endorse or promote products derived
 * from this software without specific prior written permission.
 * THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 */

typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef signed long s64;
typedef unsigned long u64;

typedef struct _reent {
    s32 _errno;
} _reent;

extern u8 D_00204799[];
extern u64 func_0019E950(u64, u64);
extern u64 func_0019E380(u64, u64);
extern u64 func_00116F20(u64, u64);

#define _U 01
#define _L 02
#define _D 04
#define _S 0x08

#define isspace(c) ((D_00204799[(c)] & _S) != 0)
#define isdigit(c) ((D_00204799[(c)] & _D) != 0)
#define isalpha(c) ((D_00204799[(c)] & (_U | _L)) != 0)
#define isupper(c) ((D_00204799[(c)] & _U) != 0)

s64 func_0018DB48(_reent *rptr, const s8 *nptr, s8 **endptr, s32 base)
{
    const s8 *s = nptr;
    u64 acc;
    s32 c;
    u64 cutoff;
    s32 neg = 0, any, cutlim;

    do {
        c = *s++;
    } while (isspace(c));
    if (c == '-') {
        neg = 1;
        c = *s++;
    } else if (c == '+') {
        c = *s++;
    }
    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0) {
        base = c == '0' ? 8 : 10;
    }
    cutoff = neg ? (u64)0x8000000000000000ULL : (u64)0x7FFFFFFFFFFFFFFFULL;
    cutlim = (s32)(func_0019E950(cutoff, (u64)base));
    cutoff = func_0019E380(cutoff, (u64)base);
    for (acc = 0, any = 0;; c = *s++) {
        if (isdigit(c)) {
            c -= '0';
        } else if (isalpha(c)) {
            c -= isupper(c) ? 'A' - 10 : 'a' - 10;
        } else {
            break;
        }
        if (c >= base) {
            break;
        }
        if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim)) {
            any = -1;
        } else {
            any = 1;
            acc = func_00116F20(acc, (u64)base);
            acc += (u64)c;
        }
    }
    if (any < 0) {
        acc = neg ? 0x8000000000000000ULL : (u64)0x7FFFFFFFFFFFFFFFLL;
        rptr->_errno = 34;
    } else if (neg) {
        acc = -acc;
    }
    if (endptr != 0) {
        *endptr = (s8 *)(any ? s - 1 : nptr);
    }
    return (s64)acc;
}
