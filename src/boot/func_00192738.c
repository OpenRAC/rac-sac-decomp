/* func_00192738 -- 472 bytes.
 *
 * A function of the boot executable at 0x00192738; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes a floating-point number as a fraction with a decimal exponent through
 * an output function and returns the number of characters, or 0 when no space
 * remains. The value converted to an integer is passed to a function that
 * reads it as the bits of a double, so the digits are not those of the value.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED23D0.c.
 */

typedef int (*FormatOutput)(void *context, unsigned int *remaining, int ch);

extern int func_001926A8(unsigned long bits);
extern int func_001936D0(FormatOutput output, void *context, unsigned int *remaining,
                         const char *format, ...);

extern const char D_00205600[]; /* "0.%d" */
extern const char D_00205608[]; /* "e+%d" */
extern const char D_00205610[]; /* "e%d" */

int func_00192738(FormatOutput output, void *context, unsigned int *remaining, double value)
{
    int count = 0;
    int exponent = 0;
    int digits;

    if (*remaining == 0)
        return 0;
    if (value < 0.0) {
        value = 0.0 - value;
        count = 1;
        output(context, remaining, '-');
        --*remaining;
    }
    if (value < 0.1) {
        while (value < 0.1) {
            value *= 10.0;
            exponent--;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            value /= 10.0;
            exponent++;
        }
    }
    digits = func_001926A8((unsigned long)(value * 1000000.0));
    count += func_001936D0(output, context, remaining, D_00205600, digits);
    if (exponent >= 0)
        count += func_001936D0(output, context, remaining, D_00205608, exponent);
    else
        count += func_001936D0(output, context, remaining, D_00205610, exponent);
    return count;
}
