/* func_0017A7B8 -- 264 bytes.
 *
 * A function of the boot executable at 0x0017A7B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Cosine of a double: small arguments go straight to the kernel function, larger
 * ones are first reduced to the range around zero, and the quadrant selects the
 * kernel and the sign. Infinity and NaN give NaN.
 *
 * This is s_cos.c of newlib (libm/math), under the notice below.
 * Adapted from rac-sac-decomp src/boot/func_0017A8C0.c.
 */

typedef int __int32_t;
typedef unsigned int __uint32_t;

typedef union {
    double value;
    struct {
        __uint32_t lsw;
        __uint32_t msw;
    } parts;
} ieee_double_shape_type;

#define GET_HIGH_WORD(i, d)                                                    \
    do {                                                                       \
        ieee_double_shape_type gh_u;                                           \
        gh_u.value = (d);                                                      \
        (i) = gh_u.parts.msw;                                                  \
    } while (0)

extern double func_0017DB80(double x, double y);
extern double func_0017E938(double x, double y, int iy);
extern int func_0017B820(double x, double *y);

double func_0017A7B8(double x) {
    double y[2], z = 0.0;
    __int32_t n, ix;

    /* High word of x. */
    GET_HIGH_WORD(ix, x);

    /* |x| ~< pi/4 */
    ix &= 0x7fffffff;
    if (ix <= 0x3fe921fb) return func_0017DB80(x, z);

    /* cos(Inf or NaN) is NaN */
    else if (ix >= 0x7ff00000)
        return x - x;

    /* argument reduction needed */
    else {
        n = func_0017B820(x, y);
        switch (n & 3) {
        case 0:
            return func_0017DB80(y[0], y[1]);
        case 1:
            return -func_0017E938(y[0], y[1], 1);
        case 2:
            return -func_0017DB80(y[0], y[1]);
        default:
            return func_0017E938(y[0], y[1], 1);
        }
    }
}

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
