/* func_00170640 -- 60 bytes.
 *
 * A function of the boot executable at 0x00170640; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the letters a to z of a string of 16-bit characters into capitals, in
 * place, and returns the string.
 */

short *func_00170640(short *text)
{
    short *p;

    for (p = text; *p; p++) {
        if (*p >= 'a' && *p <= 'z') {
            *p -= 'a' - 'A';
        }
    }
    return text;
}
