/* func_00170550 -- 92 bytes.
 *
 * A function of the boot executable at 0x00170550; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends a string of 16-bit characters to another one and returns it.
 */

short *func_00170550(short *to, const short *from)
{
    short *start = to;
    while (*to) to++;
    while ((*to++ = *from++) != 0) ;
    return start;
}
