/* func_00153490 -- 40 bytes.
 *
 * A function of the boot executable at 0x00153490; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Compares two strings and returns the difference of the first characters
 * that differ, or 0.
 */

int func_00153490(const char *a, const char *b)
{
    int x;
    int y;

    do {
        x = *a++;
        y = *b++;
    } while (x && x == y);
    return x - y;
}
