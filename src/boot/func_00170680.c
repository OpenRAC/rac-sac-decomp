/* func_00170680 -- 40 bytes.
 *
 * A function of the boot executable at 0x00170680; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Compares two strings of 16-bit characters and returns the difference of the
 * first characters that differ, or 0.
 */

int func_00170680(const short *a, const short *b)
{
    short first, second;

    do {
        first = *a++;
        second = *b++;
    } while (first && first == second);
    return first - second;
}
