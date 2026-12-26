/* func_00128670 -- 300 bytes.
 *
 * Multiplies two 32-bit numbers and divides the 64-bit product by a third. A
 * power of two shifts the product, a product below 2 to the power of 32 is
 * divided directly, and otherwise the quotient is built from two 16-bit
 * digits.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/mult64anddiv.c.
 */

/* Counts the bits below the sign bit that are equal to it. */
static __inline__ int EePlzcw(int a)
{
    int r;

    __asm__("plzcw %0,%1" : "=r"(r) : "r"(a));
    return r;
}

/* Settles one 16-bit digit of the quotient, which can be up to two too large, and its remainder. */
#define CorrectDigit(quotient, rest, part, divisor) \
{ \
    if (rest < part) { \
        quotient--; \
        rest += divisor; \
        if (rest >= divisor && rest < part) { \
            quotient--; \
            rest += divisor; \
        } \
    } \
    rest -= part; \
}

unsigned int func_00128670(unsigned int a, unsigned int b, unsigned int divisor)
{
    unsigned long product = (unsigned long)a * b;
    unsigned int high;
    unsigned int low;
    unsigned int rest;
    unsigned int rest_low;
    unsigned int divisor_high;
    unsigned int divisor_low;
    unsigned int quotient;
    unsigned int digit;
    unsigned int part;
    int shift;                          /* zero bits above the highest set bit of the divisor */

    if ((divisor & (divisor - 1)) == 0) {
        shift = divisor >> 1;
        shift = EePlzcw(shift);
        return product >> (31 - shift);
    }
    if (product >> 32 == 0)
        return (unsigned int)product / divisor;

    shift = divisor >> 1;
    shift = EePlzcw(shift);
    product <<= shift;
    divisor <<= shift;
    high = product >> 32;
    low = product;
    divisor_high = divisor >> 16;
    divisor_low = divisor & 0xFFFF;

    quotient = high / divisor_high;
    rest = high % divisor_high;
    part = quotient * divisor_low;
    rest = rest << 16 | low >> 16;
    CorrectDigit(quotient, rest, part, divisor);

    quotient <<= 16;
    digit = rest / divisor_high;
    rest_low = (rest % divisor_high) << 16 | (low & 0xFFFF);
    part = digit * divisor_low;
    CorrectDigit(digit, rest_low, part, divisor);
    return quotient | digit;
}
