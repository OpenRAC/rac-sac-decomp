/* fptosi -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * It follows the form of GCC's libgcc fp-bit.c; see THIRD_PARTY_NOTICES.md.
 *
 * EE-GCC 2.9 libgcc routine (fp-bit.c, FLOAT single-precision configuration,
 * US_SOFTWARE_GOFAST): float_to_si() = fptosi, which unpacks a float and
 * converts it to a signed integer.
 */

typedef struct {
    unsigned int kind;           /* 0x00 0=SNAN 1=QNAN 2=ZERO 3=NUMBER 4=INF */
    int sign;                    /* 0x04 */
    int exponent;                /* 0x08 */
    unsigned int fraction;       /* 0x0C */
} float_descriptor;

extern void __unpack_f(float *value, float_descriptor *out);

int fptosi(float value)
{
    float_descriptor descriptor;
    int result;

    __unpack_f(&value, &descriptor);
    if ((descriptor.kind ^ 2) == 0)
        return 0;
    if (descriptor.kind < 2)
        return 0;
    if ((descriptor.kind ^ 4) == 0)
        return descriptor.sign ? (int)0x80000000 : 0x7FFFFFFF;
    if (descriptor.exponent < 0)
        return 0;
    if (descriptor.exponent >= 0x1F)
        return descriptor.sign ? (int)0x80000000 : 0x7FFFFFFF;
    result = (int)(descriptor.fraction >> (30 - descriptor.exponent));
    if (descriptor.sign)
        result = -result;
    return result;
}
