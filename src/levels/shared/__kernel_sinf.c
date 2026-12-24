/* __kernel_sinf -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sine of x + y for a reduced argument: x is the angle, y its tail, which is
 * only used when iy is not zero.
 */

/* newlib libm/math/kf_sin.c.
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this software is freely
 * granted, provided that this notice is preserved. */

typedef union {
    float value;
    unsigned int word;
} ieee_float_shape_type;

#define GET_FLOAT_WORD(i, d)            \
    do {                                \
        ieee_float_shape_type gf_u;     \
        gf_u.value = (d);               \
        (i) = gf_u.word;                \
    } while (0)

#define half 5.0000000000e-01f
#define S1 (-1.6666667163e-01f)
#define S2 8.3333337680e-03f
#define S3 (-1.9841270114e-04f)
#define S4 2.7557314297e-06f
#define S5 (-2.5050759689e-08f)
#define S6 1.5896910177e-10f

float __kernel_sinf(float x, float y, int iy)
{
    float z, r, v;
    int ix;

    GET_FLOAT_WORD(ix, x);
    ix &= 0x7fffffff;           /* high word of x */
    if (ix < 0x32000000) {      /* |x| < 2**-27 */
        if ((int)x == 0)
            return x;
    }
    z = x * x;
    v = z * x;
    r = S2 + z * (S3 + z * (S4 + z * (S5 + z * S6)));
    if (iy == 0)
        return x + v * (S1 + z * r);
    else
        return x - ((z * (half * y - v * r) - y) - v * S1);
}
