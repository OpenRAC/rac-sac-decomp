/* isnanf -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * isnanf -- newlib libm/common/sf_isnan.c (public Newlib 1.9.0): 1 when the
 * float is a NaN. The fdlibm notice of THIRD_PARTY_NOTICES.md applies.
 */

typedef int __int32_t;
typedef unsigned int __uint32_t;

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

int isnanf(float x)
{
    __int32_t ix;
    GET_FLOAT_WORD(ix, x);
    ix &= 0x7fffffff;
    ix = 0x7f800000 - ix;
    return (int)(((__uint32_t)(ix)) >> 31);
}
