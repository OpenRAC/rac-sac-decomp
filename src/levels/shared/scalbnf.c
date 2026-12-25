/* scalbnf -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns x times 2 to the power of n, with overflow and underflow handled.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/scalbnf.c: sf_scalbn.c of newlib,
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved. Developed at
 * SunPro, a Sun Microsystems, Inc. business. Permission to use, copy, modify, and
 * distribute this software is freely granted, provided that this notice is
 * preserved.
 */

typedef union FloatWord {
    float value;
    unsigned int word;
} FloatWord;

static const float
two25   =  3.355443200e+07,
twom25  =  2.9802322388e-08,
huge   = 1.0e+30,
tiny   = 1.0e-30;

extern float copysignf(float, float);

float scalbnf(float x, int n)
{
    int k, ix;

    do { FloatWord u; u.value = x; ix = u.word; } while (0);
    k = (ix & 0x7f800000) >> 23;
    if (k == 0) {
        if ((ix & 0x7fffffff) == 0) return x;
        x *= two25;
        do { FloatWord u; u.value = x; ix = u.word; } while (0);
        k = ((ix & 0x7f800000) >> 23) - 25;
        if (n < -50000) return tiny * x;
    }
    if (k == 0xff) return x + x;
    k = k + n;
    if (k > 0xfe) return huge * copysignf(huge, x);
    if (k > 0) {
        do { FloatWord u; u.word = (ix & 0x807fffff) | (k << 23); x = u.value; } while (0);
        return x;
    }
    if (k <= -25) {
        if (n > 50000) return huge * copysignf(huge, x);
        else return tiny * copysignf(tiny, x);
    }
    k += 25;
    do { FloatWord u; u.word = (ix & 0x807fffff) | (k << 23); x = u.value; } while (0);
    return x * twom25;
}
