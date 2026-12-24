/* func_001532E8 -- 60 bytes.
 *
 * A function of the boot executable at 0x001532E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies a string and returns the copy.
 */

char *func_001532E8(char *to, const char *from)
{
    char *end;
    for (end = to; (*end++ = *from++) != 0;) ;
    return to;
}
