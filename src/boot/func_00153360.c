/* func_00153360 -- 92 bytes.
 *
 * A function of the boot executable at 0x00153360; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends a string to another one and returns it.
 */

char *func_00153360(char *to, const char *from)
{
    char *start = to;
    while (*to) to++;
    while ((*to++ = *from++) != 0) ;
    return start;
}
