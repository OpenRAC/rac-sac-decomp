/* FloatToHalfI__FUi -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts the bits of a 32-bit float to a 16-bit half float, with denormals,
 * infinity and NaN.
 */

unsigned short FloatToHalfI__FUi(unsigned int bits)
{
    int sign = (bits >> 16) & 0x8000;
    int exponent = ((bits >> 23) & 0xFF) - 0x70;
    int mantissa = bits & 0x7FFFFF;

    if (exponent <= 0) {
        if (exponent < -10)
            return 0;
        mantissa = (mantissa | 0x800000) >> (1 - exponent);
        return sign | (mantissa >> 13);
    } else if (exponent == 0x8F) {
        if (mantissa == 0)
            return sign | 0x7C00;
        mantissa >>= 13;
        return sign | 0x7C00 | mantissa | (mantissa == 0);
    } else {
        if (exponent > 30)
            return sign | 0x7C00;
        return sign | (exponent << 10) | (mantissa >> 13);
    }
}
