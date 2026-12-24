/* func_00153940 -- 136 bytes.
 *
 * A function of the boot executable at 0x00153940; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the hexadecimal digits of a string into a number. Any other character
 * counts as the digit 0. Returns 0 without a string.
 */

int func_00153940(const char *text)
{
    int value;
    if (!text) return 0;
    value = 0;
    while (*text) {
        value <<= 4;
        if (*text >= '0' && *text <= '9') value += *text - '0';
        else if (*text >= 'A' && *text <= 'F') value += *text - 'A' + 10;
        else if (*text >= 'a' && *text <= 'f') value += *text - 'a' + 10;
        text++;
    }
    return value;
}
