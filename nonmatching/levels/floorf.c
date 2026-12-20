/* floorf -- 228 bytes. FE.REL 0x0CCED0 (31 placements).
 *
 * Not a match on an accepted profile. Closest: rac5-pinned-mfc1:-O2 -G0.
 * First difference: body byte 0x18; 42 of 57 words differ. The compiled
 * body is 240 bytes.
 * With the span5 assembler of OpenRAC/rac5-sm-decomp
 * (tools/compiler/build_gnu_ee.sh span5) behind the gnu-ee-20261015
 * preprocessor and compiler, a route this project has not qualified, it
 * links exactly at all 31 placements.
 *
 * Rounds a float toward negative infinity by clearing mantissa bits.
 *
 * Adapted from rac5-sm-decomp src/boot/floorf.c.
 *
 * Reopen when that route is qualified for these bodies (a measured cause
 * and a regression control over the proved bodies), or with a source form
 * that links exactly on an accepted profile.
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

#define SET_FLOAT_WORD(d, i)                                                   \
    do {                                                                       \
        ieee_float_shape_type sf_u;                                            \
        sf_u.word = (i);                                                       \
        (d) = sf_u.value;                                                      \
    } while (0)

float floorf(float x) {
    const float huge = 1.0e30f;
    __int32_t i0, j0;
    unsigned int i;
    GET_FLOAT_WORD(i0, x);
    j0 = ((i0 >> 23) & 0xff) - 0x7f;
    if (j0 < 23) {
        if (j0 < 0) { /* raise inexact if x != 0 */
            if (huge + x > (float)0.0) { /* return 0*sign(x) if |x|<1 */
                if (i0 >= 0) {
                    i0 = 0;
                } else if ((i0 & 0x7fffffff) != 0) {
                    i0 = 0xbf800000;
                }
            }
        } else {
            i = (0x007fffff) >> j0;
            if ((i0 & i) == 0) return x; /* x is integral */
            if (huge + x > (float)0.0) { /* raise inexact flag */
                if (i0 < 0) i0 += (0x00800000) >> j0;
                i0 &= (~i);
            }
        }
    } else {
        if (j0 == 0x80) return x + x; /* inf or NaN */
        else return x;                /* x is integral */
    }
    SET_FLOAT_WORD(x, i0);
    return x;
}
