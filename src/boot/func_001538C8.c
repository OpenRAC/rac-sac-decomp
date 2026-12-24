/* func_001538C8 -- 120 bytes.
 *
 * A function of the boot executable at 0x001538C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the decimal digits of a string into a number, the last digit first.
 * The characters are not checked. Returns 0 without a string. In
 * an empty string the last digit is looked for one place before the start, as
 * the retail code does.
 */

int func_001538C8(const char *text)
{
    int value, scale;
    const char *digit;
    if (!text) return 0;
    value = 0;
    digit = text;
    while (*digit) digit++;
    digit--;
    scale = 1;
    while (digit >= text) {
        value += (*digit - '0') * scale;
        scale *= 10;
        digit--;
    }
    return value;
}
