/* func_00153708 -- 60 bytes.
 *
 * A function of the boot executable at 0x00153708; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Compares count bytes. Returns 0 when they are equal, otherwise the difference
 * of the first two that differ, cut to a signed byte.
 */

int func_00153708(const void *a, const void *b, int count)
{
    const unsigned char *x = a, *y = b;
    signed char result = 0;
    for (; count > 0; x++, y++, count--) {
        if ((result = *x - *y) != 0) break;
    }
    return result;
}
