/* func_001704D8 -- 60 bytes.
 *
 * A function of the boot executable at 0x001704D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies a string of 16-bit characters and returns the copy.
 */

short *func_001704D8(short *to, const short *from)
{
    short *end = to;
    for (; (*end++ = *from++) != 0;) ;
    return to;
}
