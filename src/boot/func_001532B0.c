/* func_001532B0 -- 52 bytes.
 *
 * A function of the boot executable at 0x001532B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the length of a string.
 */

int func_001532B0(const char *text)
{
    const char *end = text;
    while (*end) end++;
    return end - text;
}
