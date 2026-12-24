/* func_00153620 -- 228 bytes.
 *
 * A function of the boot executable at 0x00153620; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the first place of a string inside another one. Returns 0 when it does
 * not occur and the text itself when the searched string is empty.
 */

extern int func_00153708(const void *a, const void *b, int count);

static __inline__ int Length(const char *text)
{
    const char *end = text;
    while (*end) end++;
    return end - text;
}

char *func_00153620(char *text, const char *part)
{
    int left, size = Length(part);
    if (!size) return text;
    left = Length(text);
    while (left >= size) {
        left--;
        if (!func_00153708(text, part, size)) return text;
        text++;
    }
    return 0;
}
