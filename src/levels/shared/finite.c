/* finite -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether a double is neither infinite nor NaN.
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

#define GET_HIGH_WORD(i, d)             \
    do {                                \
        ieee_double_shape_type gh_u;    \
        gh_u.value = (d);               \
        (i) = gh_u.parts.msw;           \
    } while (0)

int finite(double x)
{
    __int32_t hx;
    GET_HIGH_WORD(hx, x);
    return (int)((__uint32_t)((hx & 0x7fffffff) - 0x7ff00000) >> 31);
}
