/* SCUS_976.23 0x001926A8, sdk991111-ee-sdk-as:-O2 -G0.
 * First differing byte at 0x001926E8 (152 bytes linked).
 * The C shift masks the count to six bits, which is the hardware rule. The compiler emits an explicit mask absent from the original instruction stream.
 */

/* Adapted from OpenRAC/rac1-decomp 84bd565ff5d0, src/core/kernel/kprintf.c. */

int func_001926A8(unsigned long bits) {
    long exponent = (long)((bits << 1) >> 53);
    exponent -= 1075;
    if (exponent < -53)
        return 0;
    if (exponent >= 13)
        return 9999;
    bits = (bits << 12) >> 12;
    bits |= 1UL << 52;
    if (exponent < 0) {
        exponent = -exponent;
        bits >>= ((unsigned int)(exponent - 2) & 63);
        if ((bits & 3) == 3)
            bits = (bits >> 2) + 1;
        else
            bits >>= 2;
    } else {
        bits <<= (int)exponent;
    }
    return (int)bits;
}
