/* func_00153888 -- 60 bytes.
 *
 * A function of the boot executable at 0x00153888; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Skips the spaces, tabs and line feeds at the start of a string.
 */

char *func_00153888(char *text)
{
    while (*text && (*text == ' ' || *text == '\t' || *text == '\n')) text++;
    return text;
}
