/* func_00170960 -- 60 bytes.
 *
 * A function of the boot executable at 0x00170960; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Skips the spaces, tabs and line feeds at the start of a string of 16-bit
 * characters and returns the place after them. The retail code tests for the
 * end mark before it looks for the three characters, and so does this.
 */

short *func_00170960(short *text)
{
    while (*text && (*text == ' ' || *text == '\t' || *text == '\n'))
        text++;
    return text;
}
