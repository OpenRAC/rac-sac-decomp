/* __kernel_tanf -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tangent of x + y for a reduced argument, by a polynomial; y is the tail of x.
 * Returns the tangent when iy is 1 and minus its reciprocal when iy is -1.
 *
 * Follows newlib libm/math/kf_tan.c.
 *
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 * Developed at SunPro, a Sun Microsystems, Inc. business. Permission to use, copy,
 * modify, and distribute this software is freely granted, provided that this
 * notice is preserved.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__kernel_tanf.c.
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

extern float fabsf(float x);

extern const float D_FE_0013ED30[13];                /* the coefficients of the polynomial */

static const float one = 1.0000000000e+00, /* 0x3f800000 */
    pio4 = 7.8539812565e-01,               /* 0x3f490fda */
    pio4lo = 3.7748947079e-08;             /* 0x33222168 */

float __kernel_tanf(float x, float y, int iy)
{
    float z, r, v, w, s;
    __int32_t ix, hx;
    GET_FLOAT_WORD(hx, x);
    ix = hx & 0x7fffffff; /* high word of |x| */
    if (ix < 0x31800000)  /* x < 2**-28 */
    {
        if ((int)x == 0) { /* generate inexact */
            if ((ix | (iy + 1)) == 0)
                return one / fabsf(x);
            else
                return (iy == 1) ? x : -one / x;
        }
    }
    if (ix >= 0x3f2ca140) { /* |x|>=0.6744 */
        if (hx < 0) {
            x = -x;
            y = -y;
        }
        z = pio4 - x;
        w = pio4lo - y;
        x = z + w;
        y = 0.0;
    }
    z = x * x;
    w = z * z;
    /* Break x^5*(D_FE_0013ED30[1]+x^2*D_FE_0013ED30[2]+...) into
     *	  x^5(D_FE_0013ED30[1]+x^4*D_FE_0013ED30[3]+...+x^20*D_FE_0013ED30[11]) +
     *	  x^5(x^2*(D_FE_0013ED30[2]+x^4*D_FE_0013ED30[4]+...+x^22*[T12]))
     */
    r = D_FE_0013ED30[1] + w * (D_FE_0013ED30[3] + w * (D_FE_0013ED30[5] + w * (D_FE_0013ED30[7] + w * (D_FE_0013ED30[9] + w * D_FE_0013ED30[11]))));
    v = z * (D_FE_0013ED30[2] + w * (D_FE_0013ED30[4] + w * (D_FE_0013ED30[6] + w * (D_FE_0013ED30[8] + w * (D_FE_0013ED30[10] + w * D_FE_0013ED30[12])))));
    s = z * x;
    r = y + z * (s * (r + v) + y);
    r += D_FE_0013ED30[0] * s;
    w = x + r;
    if (ix >= 0x3f2ca140) {
        v = (float)iy;
        return (float)(1 - ((hx >> 30) & 2))
               * (v - (float)2.0 * (x - (w * w / (w + v) - r)));
    }
    if (iy == 1)
        return w;
    else { /* if allow error up to 2 ulp,
              simply return -1.0/(x+r) here */
        /*  compute -1.0/(x+r) accurately */
        float a, t;
        __int32_t i;
        z = w;
        GET_FLOAT_WORD(i, z);
        SET_FLOAT_WORD(z, i & 0xfffff000);
        v = r - (z - x);          /* z+v = r+x */
        t = a = -(float)1.0 / w;  /* a = -1.0/w */
        GET_FLOAT_WORD(i, t);
        SET_FLOAT_WORD(t, i & 0xfffff000);
        s = (float)1.0 + t * z;
        return t + a * (s + t * v);
    }
}
