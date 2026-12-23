/* HalfToFloatI__FUs -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a 16-bit half precision number to the bits of a 32-bit float.
 */

int HalfToFloatI__FUs(unsigned short half)
{
    int sign = (half >> 15) & 0x1;
    int mantissa = half & 0x3FF;
    int exponent = (half >> 10) & 0x1F;

    if (exponent == 0) {
        if (mantissa == 0) {
            return sign << 31;
        }
        while (!(mantissa & 0x400)) {
            mantissa <<= 1;
            exponent -= 1;
        }
        exponent += 1;
        mantissa &= ~0x400;
    } else if (exponent == 31) {
        if (mantissa == 0) {
            return (sign << 31) | 0x7F800000;
        }
        return (sign << 31) | 0x7F800000 | (mantissa << 13);
    }
    exponent = exponent + (127 - 15);
    mantissa = mantissa << 13;
    return (sign << 31) | (exponent << 23) | mantissa;
}
