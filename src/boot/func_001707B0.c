/* func_001707B0 -- 228 bytes.
 *
 * A function of the boot executable at 0x001707B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks for a string of 16-bit characters inside another one. Returns the
 * first place where it is found, the text itself when the wanted string is
 * empty, or 0. The comparison gets the number of characters as its size.
 */

extern int func_00153708(const void *a, const void *b, int size);

static __inline__ int Length(const short *text)
{
    const short *end = text;

    while (*end) end++;
    return end - text;
}

short *func_001707B0(short *text, const short *wanted)
{
    int size = Length(wanted);
    int left;

    if (!size)
        return text;
    left = Length(text);
    while (left >= size) {
        left--;
        if (!func_00153708(text, wanted, size))
            return text;
        text++;
    }
    return 0;
}
