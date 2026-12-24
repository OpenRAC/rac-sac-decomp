/* func_001534B8 -- 52 bytes.
 *
 * A function of the boot executable at 0x001534B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Compares at most count characters of two strings, but always the first
 * one, and returns the difference of the last ones compared.
 */

int func_001534B8(const char *a, const char *b, int count)
{
    int i = 0;
    int x;
    int y;

    do {
        x = *a++;
        y = *b++;
        i++;
    } while (x && x == y && i < count);
    return x - y;
}
