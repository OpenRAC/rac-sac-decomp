/* func_00170A18 -- 72 bytes.
 *
 * A function of the boot executable at 0x00170A18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns a string of 16-bit characters into one of bytes in place: keeps the
 * lower byte of every character and ends at the first one whose lower byte is
 * 0. Returns the string, or 0 when there is none.
 */

char *func_00170A18(char *text)
{
    char *from, *to;
    if (!text) return 0;
    for (from = text, to = text; *from; from += 2) {
        *to++ = *from;
    }
    *to = 0;
    return text;
}
