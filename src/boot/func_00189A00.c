/* func_00189A00 -- 116 bytes.
 *
 * A function of the boot executable at 0x00189A00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the first occurrence of one string in another and returns a pointer
 * to it, or 0 when there is none. An empty pattern is found at the start,
 * also in an empty text.
 */

char *func_00189A00(const char *text, const char *pattern)
{
    int i;

    if (*text == 0)
        return *pattern ? 0 : (char *)text;
    while (*text != 0) {
        for (i = 0;; i++) {
            if (pattern[i] == 0)
                return (char *)text;
            if (pattern[i] != text[i])
                break;
        }
        text++;
    }
    return 0;
}
