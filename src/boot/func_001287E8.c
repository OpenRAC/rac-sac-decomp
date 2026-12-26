/* func_001287E8 -- 172 bytes.
 *
 * radfloor in the table of names of the executable: rounds a float down to a whole number by
 * its bits. A value below one in size gives 0 or -1 by its sign, a value without fraction bits
 * is returned as it is, and otherwise the fraction bits are cleared and one is taken off when
 * a negative value changed.
 *
 * Reconstructed form: a check with an empty body asks whether the value is not a number, that is
 * the largest exponent and a value that differs from itself. The compiler removes it, so the
 * retail code has no instruction for it. It shows in two registers: the exponent is in $v1 and
 * the bits of the value are in $a0. Without the check the two change places.
 *
 * The object of this route ends with one zero word that fills it to eight bytes, and the
 * executable holds the same zero word in front of the next function.
 */

float func_001287E8(float value)
{
    int bits = *(int *)&value;
    int exponent;
    int shift;
    float result;

    exponent = ((bits >> 23) & 0xFF) - 127;
    if (exponent < 0)
        return (bits & 0x80000000) && bits != 0x80000000 ? -1.0f : 0.0f;
    if (exponent == 128 && value != value) { }
    shift = 23 - exponent;
    if (shift <= 0)
        return value;
    bits &= 0xFFFFFFFF << shift;
    result = *(float *)&bits;
    if (value < 0.0f && result != value)
        result -= 1.0f;
    return result;
}
