/* func_001709A0 -- 120 bytes.
 *
 * A function of the boot executable at 0x001709A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads a decimal number from a string of 16-bit characters, from the last
 * digit to the first. Returns 0 when there is no string.
 */

int func_001709A0(const short *text)
{
    const short *digit;
    int value, scale;

    if (!text)
        return 0;
    value = 0;
    digit = text;
    while (*digit) digit++;
    scale = 1;
    for (digit--; digit >= text; digit--) {
        value += (*digit - '0') * scale;
        scale *= 10;
    }
    return value;
}
