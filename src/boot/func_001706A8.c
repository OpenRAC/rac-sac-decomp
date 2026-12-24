/* func_001706A8 -- 52 bytes.
 *
 * A function of the boot executable at 0x001706A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Compares at most count characters of two strings of 16-bit characters and
 * returns the difference of the last pair read. At least one pair is read.
 */

int func_001706A8(const short *a, const short *b, int count)
{
    short first, second;
    int i = 0;

    do {
        first = *a++;
        second = *b++;
        i++;
    } while (first && first == second && i < count);
    return first - second;
}
