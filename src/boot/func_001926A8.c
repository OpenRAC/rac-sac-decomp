/* func_001926A8 -- 144 bytes.
 *
 * A function of the boot executable at 0x001926A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts the bit pattern of a double to an integer and ignores its sign. The
 * value is shifted to a quarter unit and rounded up only when both extra bits
 * are set. It returns 0 for values far below one and 9999 for exponents that
 * are too large.
 *
 * For a value from 2^51 up to 2^52 the first shift count is -1, as in the
 * retail code, where it acts as 63 and the result is 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED2340.c.
 */

int func_001926A8(unsigned long bits)
{
    long exponent;

    exponent = (bits << 1) >> 53;
    exponent -= 0x433;
    if (exponent < -53)
        return 0;
    if (exponent >= 13)
        return 9999;
    bits = (bits << 12) >> 12;
    bits |= 0x10000000000000;
    if (exponent < 0) {
        exponent = -exponent;
        bits >>= exponent - 2;
        if ((bits & 3) == 3)
            bits = (bits >> 2) + 1;
        else
            bits >>= 2;
    } else {
        bits <<= exponent;
    }
    return bits;
}
