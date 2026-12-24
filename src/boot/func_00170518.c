/* func_00170518 -- 52 bytes.
 *
 * A function of the boot executable at 0x00170518; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies a string of 16-bit characters, at most count of them, and returns
 * the copy. A string that is cut off gets no end mark.
 */

short *func_00170518(short *to, const short *from, int count)
{
    short *start = to;
    while (count--) {
        if ((*to++ = *from++) == 0) break;
    }
    return start;
}
