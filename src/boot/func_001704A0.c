/* func_001704A0 -- 56 bytes.
 *
 * A function of the boot executable at 0x001704A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the length of a string of 16-bit characters.
 */

int func_001704A0(const short *text)
{
    const short *end = text;
    while (*end) end++;
    return end - text;
}
