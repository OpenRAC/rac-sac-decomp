/* func_001535C0 -- 92 bytes.
 *
 * A function of the boot executable at 0x001535C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the first place of a character in a string. Returns 0 when it does not
 * occur; the end mark is not searched.
 */

static __inline__ int Length(const char *text)
{
    const char *end = text;
    while (*end) end++;
    return end - text;
}

char *func_001535C0(char *text, int character)
{
    int count = Length(text);
    while (count) {
        count--;
        if (*text == character) return text;
        text++;
    }
    return 0;
}
