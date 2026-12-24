/* func_0017CDD8 -- 2188 bytes.
 *
 * A function of the boot executable at 0x0017CDD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Raises a single-precision x to the power y (newlib ef_pow.c). It settles the special
 * cases first, then forms log2(x) in two parts, multiplies it by y in
 * two parts, raises 2 to the fraction and scales the result.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__ieee754_powf.c.
 */

/* The algorithm and its tables are those of the fdlibm power function:
 *
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */
typedef union {
    float value;
    unsigned int word;
} FloatWord;

#define GET_FLOAT_WORD(i, d) \
    do {                     \
        FloatWord gf_u;      \
        gf_u.value = (d);    \
        (i) = gf_u.word;     \
    } while (0)

#define SET_FLOAT_WORD(d, i) \
    do {                     \
        FloatWord sf_u;      \
        sf_u.word = (i);     \
        (d) = sf_u.value;    \
    } while (0)

/* Drop the low 12 bits, so that a product with another such number is exact. */
#define TRUNCATE(d, word)                      \
    GET_FLOAT_WORD(word, d);                   \
    SET_FLOAT_WORD(d, (word) & 0xFFFFF000)

/* The tables for 1.0 and 1.5: the points themselves, and their base 2 logarithms in two parts. */
extern const float D_00203CE0[]; /* 1.0, 1.5 */
extern const float D_00203CE8[]; /* 0.0, high part */
extern const float D_00203CF0[]; /* 0.0, low part */
extern const float D_00203D64;   /* huge * huge: infinity */
static const float zero = 0.0f;
static const float one = 1.0f;
static const float two = 2.0f;
static const float two24 = 16777216.0f;
static const float huge = 1.0e30f;
static const float tiny = 1.0e-30f;
static const float L1 = 0.6000000238418579f;
static const float L2 = 0.4285714328289032f;
static const float L3 = 0.3333333432674408f;
static const float L4 = 0.2727281153202057f;
static const float L5 = 0.23066075146198273f;
static const float L6 = 0.20697501301765442f;
static const float P1 = 0.1666666716337204f;
static const float P2 = -0.0027777778450399637f;
static const float P3 = 6.61375597701408e-05f;
static const float P4 = -1.6533901998627698e-06f;
static const float P5 = 4.138136944220605e-08f;
static const float lg2 = 0.6931471824645996f;
static const float lg2_h = 0.693145751953125f;
static const float lg2_l = 1.4286065379565116e-06f;
static const float ovt = 4.299566569443414e-08f;
static const float cp = 0.9617967009544373f;
static const float cp_h = 0.9617919921875f;
static const float cp_l = 4.701738362200558e-06f;
static const float ivln2 = 1.4426950216293335f;
static const float ivln2_h = 1.44268798828125f;
static const float ivln2_l = 7.052607543300837e-06f;

extern float func_0017DA48(float x);
extern float func_001801F0(float x);
extern float func_00180348(float x, int n);

float func_0017CDD8(float x, float y)
{
    float z, ax, z_h, z_l, p_h, p_l;
    float y1, t1, t2, r, s, t, u, v, w;
    int i, j, k, yisint, n;
    int hx, hy, ix, iy, is;

    GET_FLOAT_WORD(hx, x);
    GET_FLOAT_WORD(hy, y);
    ix = hx & 0x7FFFFFFF;
    iy = hy & 0x7FFFFFFF;

    if (iy == 0)
        return one;
    if (ix > 0x7F800000 || iy > 0x7F800000)
        return x + y;

    /* For a negative x: 0 when y is not an integer, 1 when it is odd, 2 when it is even. */
    yisint = 0;
    if (hx < 0) {
        if (iy >= 0x4B800000) {
            yisint = 2;
        } else if (iy >= 0x3F800000) {
            k = (iy >> 23) - 0x7F;
            j = iy >> (23 - k);
            if ((j << (23 - k)) == iy)
                yisint = 2 - (j & 1);
        }
    }

    if (iy == 0x7F800000) {
        if (ix == 0x3F800000)
            return y - y;
        else if (ix > 0x3F800000)
            return hy >= 0 ? y : zero;
        else
            return hy < 0 ? -y : zero;
    }
    if (iy == 0x3F800000) {
        if (hy < 0)
            return one / x;
        else
            return x;
    }
    if (hy == 0x40000000)
        return x * x;
    if (hy == 0x3F000000) {
        if (hx >= 0)
            return func_0017DA48(x);
    }

    ax = func_001801F0(x);
    if (ix == 0x7F800000 || ix == 0 || ix == 0x3F800000) {
        z = ax;
        if (hy < 0)
            z = one / z;
        if (hx < 0) {
            if (((ix - 0x3F800000) | yisint) == 0)
                z = (z - z) / (z - z);
            else if (yisint == 1)
                z = -z;
        }
        return z;
    }

    if (((((unsigned int)hx >> 31) - 1) | yisint) == 0)
        return (x - x) / (x - x);

    if (iy > 0x4D000000) {
        /* A huge y: over- or underflow unless x is very close to 1. */
        if (ix < 0x3F7FFFF8)
            return hy < 0 ? D_00203D64 : tiny * tiny;
        if (ix > 0x3F800007)
            return hy > 0 ? D_00203D64 : tiny * tiny;
        t = x - 1;
        w = (t * t) * (0.5f - t * (0.333333333333f - t * 0.25f));
        u = ivln2_h * t;
        v = t * ivln2_l - w * ivln2;
        t1 = u + v;
        TRUNCATE(t1, is);
        t2 = v - (t1 - u);
    } else {
        float s2, s_h, s_l, t_h, t_l;

        n = 0;
        if (ix < 0x00800000) {
            ax *= two24;
            n -= 24;
            GET_FLOAT_WORD(ix, ax);
        }
        n += (ix >> 23) - 0x7F;
        j = ix & 0x007FFFFF;
        ix = j | 0x3F800000;
        if (j <= 0x1CC471) {
            k = 0;
        } else if (j < 0x5DB3D7) {
            k = 1;
        } else {
            k = 0;
            n += 1;
            ix -= 0x00800000;
        }
        SET_FLOAT_WORD(ax, ix);

        u = ax - D_00203CE0[k];
        v = one / (ax + D_00203CE0[k]);
        s = u * v;
        s_h = s;
        TRUNCATE(s_h, is);
        SET_FLOAT_WORD(t_h, ((ix >> 1) | 0x20000000) + 0x0040000 + (k << 21));
        t_l = ax - (t_h - D_00203CE0[k]);
        s_l = v * ((u - s_h * t_h) - s_h * t_l);
        s2 = s * s;
        r = s2 * s2 * (L1 + s2 * (L2 + s2 * (L3 + s2 * (L4 + s2 * (L5 + s2 * L6)))));
        r += s_l * (s_h + s);
        s2 = s_h * s_h;
        t_h = 3.0f + s2 + r;
        TRUNCATE(t_h, is);
        t_l = r - ((t_h - 3.0f) - s2);
        u = s_h * t_h;
        v = s_l * t_h + t_l * s;
        p_h = u + v;
        TRUNCATE(p_h, is);
        p_l = v - (p_h - u);
        z_h = cp_h * p_h;
        z_l = cp_l * p_h + p_l * cp + D_00203CF0[k];
        t = (float)n;
        t1 = ((z_h + z_l) + D_00203CE8[k]) + t;
        TRUNCATE(t1, is);
        t2 = z_l - (((t1 - t) - D_00203CE8[k]) - z_h);
    }

    s = one;
    if (((((unsigned int)hx >> 31) - 1) | (yisint - 1)) == 0)
        s = -one;

    y1 = y;
    TRUNCATE(y1, is);
    p_l = (y - y1) * t1 + y * t2;
    p_h = y1 * t1;
    z = p_l + p_h;
    GET_FLOAT_WORD(j, z);
    if (j > 0x43000000) {
        return s * huge * huge;
    } else if (j == 0x43000000) {
        if (p_l + ovt > z - p_h)
            return s * huge * huge;
    } else if ((j & 0x7FFFFFFF) > 0x43160000) {
        return s * tiny * tiny;
    } else if (j == 0xC3160000) {
        if (p_l <= z - p_h)
            return s * tiny * tiny;
    }

    i = j & 0x7FFFFFFF;
    k = (i >> 23) - 0x7F;
    n = 0;
    if (i > 0x3F000000) {
        n = j + (0x00800000 >> (k + 1));
        k = ((n & 0x7FFFFFFF) >> 23) - 0x7F;
        SET_FLOAT_WORD(t, n & ~(0x007FFFFF >> k));
        n = ((n & 0x007FFFFF) | 0x00800000) >> (23 - k);
        if (j < 0)
            n = -n;
        p_h -= t;
    }
    t = p_l + p_h;
    TRUNCATE(t, is);
    u = t * lg2_h;
    v = (p_l - (t - p_h)) * lg2 + t * lg2_l;
    z = u + v;
    w = v - (z - u);
    t = z * z;
    t1 = z - t * (P1 + t * (P2 + t * (P3 + t * (P4 + t * P5))));
    r = (z * t1) / (t1 - two) - (w + z * w);
    z = one - (r - z);
    GET_FLOAT_WORD(j, z);
    j += n << 23;
    if ((j >> 23) <= 0)
        z = func_00180348(z, n);
    else
        SET_FLOAT_WORD(z, j);
    return s * z;
}
