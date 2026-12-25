/* func_00193628 -- 88 bytes.
 *
 * A function of the boot executable at 0x00193628; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Output function of the formatters that write into memory: stores one character
 * and counts down the room that is left. The last free place always gets a zero.
 * Without room it stores nothing. Returns 1; a character value of 256 or more
 * ends the text instead and returns 0.
 */

int func_00193628(void *context, unsigned int *remaining, int ch)
{
    char **output = context;

    if (*remaining == 0)
        return 1;
    if (ch < 256) {
        if (*remaining == 1)
            ch = 0;
        *(*output)++ = ch;
        (*remaining)--;
        return 1;
    }
    **output = 0;
    return 0;
}
