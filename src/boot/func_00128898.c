/* func_00128898 -- 192 bytes.
 *
 * A function of the boot executable at 0x00128898; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rounds a float up to a whole number. It first rounds down on the bits of
 * the float, by clearing the fraction bits that the exponent leaves, and
 * adds one when the result is below the value. The variable that held the
 * exponent then holds the number of fraction bits.
 */

static inline float Floor(float value)
{
    int bits = *(int *)&value;
    int exponent;
    float result;

    exponent = ((bits >> 23) & 0xFF) - 127;
    if (exponent < 0)
        return (bits & 0x80000000) && bits != 0x80000000 ? -1.0f : 0.0f;
    exponent = 23 - exponent;
    if (exponent <= 0)
        return value;
    bits &= 0xFFFFFFFF << exponent;
    result = *(float *)&bits;
    if (value < 0.0f && result != value)
        result -= 1.0f;
    return result;
}

float func_00128898(float value)
{
    float result = Floor(value);

    if (result < value)
        result += 1.0f;
    return result;
}
