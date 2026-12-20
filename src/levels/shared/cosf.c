/* cosf -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Single-precision cosine with argument reduction for large angles.
 *
 * Adapted from rac5-sm-decomp src/boot/cosf.c.
 */
typedef int __int32_t;

typedef union {
    float value;
    __int32_t word;
} ieee_float_shape_type;

#define GET_FLOAT_WORD(i, d)                                                   \
    do {                                                                       \
        ieee_float_shape_type gf_u;                                            \
        gf_u.value = (d);                                                      \
        (i) = gf_u.word;                                                       \
    } while (0)


extern float __kernel_cosf(float x, float y);
extern float __kernel_sinf(float x, float y, int iy);
extern int __ieee754_rem_pio2f(float x, float *y);

float cosf(float x) {
    float y[2], z = 0.0;
    __int32_t n, ix;
    GET_FLOAT_WORD(ix, x);
    /* |x| ~< pi/4 */
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fd8) return __kernel_cosf(x, z);
    /* cos(Inf or NaN) is NaN */
    else if (ix >= 0x7f800000)
        return x - x;
    /* argument reduction needed */
    else {
        n = __ieee754_rem_pio2f(x, y);
        switch (n & 3) {
        case 0:
            return __kernel_cosf(y[0], y[1]);
        case 1:
            return -__kernel_sinf(y[0], y[1], 1);
        case 2:
            return -__kernel_cosf(y[0], y[1]);
        default:
            return __kernel_sinf(y[0], y[1], 1);
        }
    }
}

