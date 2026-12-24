/* func_0017C7F8 -- 692 bytes.
 *
 * A function of the boot executable at 0x0017C7F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Exponential of a float (newlib ef_exp.c): the argument is reduced by a
 * multiple of ln 2, a polynomial gives the rest, and the exponent is added
 * back. For an argument below 2**-28 the exponent k has no value of its own;
 * the test there is always true and returns first, as in newlib.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__ieee754_expf.c.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

typedef int __int32_t;
typedef unsigned int __uint32_t;

typedef union {
    float value;
    __uint32_t word;
} ieee_float_shape_type;

#define GET_FLOAT_WORD(i, d)                                                   \
    do {                                                                       \
        ieee_float_shape_type gf_u;                                            \
        gf_u.value = (d);                                                      \
        (i) = gf_u.word;                                                       \
    } while (0)

#define SET_FLOAT_WORD(d, i)                                                   \
    do {                                                                       \
        ieee_float_shape_type sf_u;                                            \
        sf_u.word = (i);                                                       \
        (d) = sf_u.value;                                                      \
    } while (0)

extern const float D_00203C68[2]; /* 0.5, -0.5 */
extern const float D_00203C80[2]; /* ln 2, high part, and its negative */
extern const float D_00203C88[2]; /* ln 2, low part, and its negative */
extern const float D_00203CA8; /* huge * huge */

static const float one = 1.0, huge = 1.0e+30,
                   twom100 = 7.8886090522e-31, /* 2**-100=0x0d800000 */
    o_threshold = 8.8721679688e+01,            /* 0x42b17180 */
    u_threshold = -1.0397208405e+02,           /* 0xc2cff1b5 */
    invln2 = 1.4426950216e+00,                 /* 0x3fb8aa3b */
    P1 = 1.6666667163e-01,                     /* 0x3e2aaaab */
    P2 = -2.7777778450e-03,                    /* 0xbb360b61 */
    P3 = 6.6137559770e-05,                     /* 0x388ab355 */
    P4 = -1.6533901999e-06,                    /* 0xb5ddea0e */
    P5 = 4.1381369442e-08;                     /* 0x3331bb4c */

float func_0017C7F8(float x)
{
    float y, hi, lo, c, t;
    __int32_t k, xsb;
    __uint32_t hx;

    GET_FLOAT_WORD(hx, x);
    xsb = (hx >> 31) & 1; /* sign bit of x */
    hx &= 0x7fffffff;     /* high word of |x| */

    /* filter out non-finite argument */
    if (hx >= 0x42b17218) { /* if |x|>=88.721... */
        if (hx > 0x7f800000) return x + x; /* NaN */
        if (hx == 0x7f800000)
            return (xsb == 0) ? x : 0.0;            /* exp(+-inf)={inf,0} */
        if (x > o_threshold) return D_00203CA8;      /* overflow */
        if (x < u_threshold) return twom100 * twom100; /* underflow */
    }

    /* argument reduction */
    if (hx > 0x3eb17218) {     /* if  |x| > 0.5 ln2 */
        if (hx < 0x3F851592) { /* and |x| < 1.5 ln2 */
            hi = x - D_00203C80[xsb];
            lo = D_00203C88[xsb];
            k = 1 - xsb - xsb;
        } else {
            k = invln2 * x + D_00203C68[xsb];
            t = k;
            hi = x - t * D_00203C80[0]; /* the product is exact here */
            lo = t * D_00203C88[0];
        }
        x = hi - lo;
    } else if (hx < 0x31800000) { /* when |x|<2**-28 */
        if (huge + x > one) return one + x; /* trigger inexact */
    } else
        k = 0;

    /* x is now in primary range */
    t = x * x;
    c = x - t * (P1 + t * (P2 + t * (P3 + t * (P4 + t * P5))));
    if (k == 0)
        return one - ((x * c) / (c - (float)2.0) - x);
    else
        y = one - ((lo - (x * c) / ((float)2.0 - c)) - hi);
    if (k >= -125) {
        __uint32_t hy;
        GET_FLOAT_WORD(hy, y);
        SET_FLOAT_WORD(y, hy + (k << 23)); /* add k to y's exponent */
        return y;
    } else {
        __uint32_t hy;
        GET_FLOAT_WORD(hy, y);
        SET_FLOAT_WORD(y, hy + ((k + 100) << 23)); /* add k to y's exponent */
        return y * twom100;
    }
}
