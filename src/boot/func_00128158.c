/* func_00128158 -- 344 bytes.
 *
 * A function of the boot executable at 0x00128158; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the sine of an angle in radians. An angle outside minus to plus one
 * turn is first reduced by the rounded-down number of turns, computed on the
 * bits of the float. The angle is then moved back by a quarter turn, made
 * positive, brought back below one turn and passed to the cosine routine.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/radsin.c.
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

    bits.f = value;
    exponent = ((bits.i >> 23) & 0xFF) - 127;
    if (exponent < 0) {
        float below;

        if ((bits.i & 0x80000000) && bits.i != 0x80000000)
            below = -1.0f;
        else
            below = 0.0f;
        return below;
    } else {
        float result = value;

        shift = 23 - exponent;
        if (shift > 0) {
            bits.i &= 0xFFFFFFFF << shift;
            result = bits.f;
            if (value < 0.0f && result != value)
                result -= 1.0f;
        }
        return result;
    }
}

float func_00128158(float angle)
{
    if (angle > 6.2831854820251465f || angle < -6.2831854820251465f)
        angle -= Floor(angle * 0.15915493667125702f) * 6.2831854820251465f;
    angle -= 1.5707963705062866f;
    if (angle < 0.0f)
        angle = -angle;
    if (angle > 6.2831854820251465f)
        angle -= 6.2831854820251465f;
    return func_00127D60(angle);
}
