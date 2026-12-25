/* func_00128958 -- 272 bytes.
 *
 * A function of the boot executable at 0x00128958; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the cosine of an angle in radians. It takes the absolute value,
 * reduces values above one turn by the rounded-down number of turns, computed
 * on the bits of the float, and passes the rest to the cosine routine for one
 * turn.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/radcos.c.
 */

typedef union {
    float f;
    int i;
} FloatBits;

extern float func_00127D60(float angle);

static inline float Floor(float value)
{
    FloatBits bits;
    int exponent;
    int shift;
    float result;

    bits.f = value;
    exponent = ((bits.i >> 23) & 0xFF) - 127;
    if (exponent < 0)
        return (bits.i & 0x80000000) && bits.i != 0x80000000 ? -1.0f : 0.0f;
    shift = 23 - exponent;
    if (shift <= 0)
        return value;
    bits.i &= 0xFFFFFFFF << shift;
    result = bits.f;
    if (value < 0.0f && result != value)
        result -= 1.0f;
    return result;
}

float func_00128958(float angle)
{
    if (angle < 0.0f)
        angle = -angle;
    if (angle > 6.2831854820251465f)
        angle -= Floor(angle * 0.15915493667125702f) * 6.2831854820251465f;
    return func_00127D60(angle);
}
