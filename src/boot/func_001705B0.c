/* func_001705B0 -- 100 bytes.
 *
 * A function of the boot executable at 0x001705B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends at most count characters of a string of 16-bit characters to
 * another one, closes it with an end mark and returns it. Nothing changes
 * when count is 0.
 */

short *func_001705B0(short *to, const short *from, int count)
{
    short *start = to;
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
