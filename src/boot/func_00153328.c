/* func_00153328 -- 52 bytes.
 *
 * A function of the boot executable at 0x00153328; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies a string, at most count characters, and returns the copy. A string
 * that is cut off gets no end mark.
 */

char *func_00153328(char *to, const char *from, int count)
{
    char *start = to;
    while (count--) {
        if ((*to++ = *from++) == 0) break;
    }
    return start;
}
