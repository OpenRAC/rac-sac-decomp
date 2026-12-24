/* func_001533C0 -- 100 bytes.
 *
 * A function of the boot executable at 0x001533C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends at most count characters of a string to another one, closes it with
 * an end mark and returns it.
 */

char *func_001533C0(char *to, const char *from, int count)
{
    char *start = to;
    if (count) {
        while (*to) to++;
        while ((*to++ = *from++) != 0) {
            if (--count == 0) {
                *to = 0;
                break;
            }
        }
    }
    return start;
}
