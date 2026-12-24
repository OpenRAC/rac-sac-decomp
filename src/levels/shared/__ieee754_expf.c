/* __ieee754_expf -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Exponential of a float, from the SunPro fdlibm (newlib ef_exp.c): the argument is
 * reduced by a multiple of ln 2, a polynomial gives the rest, and the exponent is added back.
 *
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__ieee754_expf.c.
 */

typedef int __int32_t;
typedef unsigned int __uint32_t;

typedef union {
    float value;
    __uint32_t word;
} ieee_float_shape_type;

#define GET_FLOAT_WORD(i, d) \
    do { \
        ieee_float_shape_type gf_u; \
        gf_u.value = (d); \
        (i) = gf_u.word; \
    } while (0)

#define SET_FLOAT_WORD(d, i) \
    do { \
        ieee_float_shape_type sf_u; \
        sf_u.word = (i); \
        (d) = sf_u.value; \
    } while (0)

extern const float D_FE_0013E758[2]; /* ln2HI */
extern const float D_FE_0013E760[2]; /* ln2LO */
extern const float D_FE_0013E780;    /* huge * huge */

extern const float D_FE_0013E740[2]; /* halF */
#define one ((float)1.0)
#define huge ((float)1.0e+30)
#define twom100 ((float)7.8886090522e-31) /* 2**-100=0x0d800000 */
#define o_threshold ((float)8.8721679688e+01) /* 0x42b17180 */
#define u_threshold ((float)-1.0397208405e+02) /* 0xc2cff1b5 */
#define invln2 ((float)1.4426950216e+00) /* 0x3fb8aa3b */
#define P1 ((float)1.6666667163e-01) /* 0x3e2aaaab */
#define P2 ((float)-2.7777778450e-03) /* 0xbb360b61 */
#define P3 ((float)6.6137559770e-05) /* 0x388ab355 */
#define P4 ((float)-1.6533901999e-06) /* 0xb5ddea0e */
#define P5 ((float)4.1381369442e-08) /* 0x3331bb4c */

float __ieee754_expf(float x) /* default IEEE double exp */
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
        if (x > o_threshold) return D_FE_0013E780;      /* overflow */
        if (x < u_threshold) return twom100 * twom100; /* underflow */
    }

    /* argument reduction */
    if (hx > 0x3eb17218) {     /* if  |x| > 0.5 ln2 */
        if (hx < 0x3F851592) { /* and |x| < 1.5 ln2 */
            hi = x - D_FE_0013E758[xsb];
            lo = D_FE_0013E760[xsb];
            k = 1 - xsb - xsb;
        } else {
            k = invln2 * x + D_FE_0013E740[xsb];
            t = k;
            hi = x - t * D_FE_0013E758[0]; /* t*D_FE_0013E758 is exact here */
            lo = t * D_FE_0013E760[0];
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
