/* func_00153748 -- 128 bytes.
 *
 * A function of the boot executable at 0x00153748; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies count bytes and returns the destination. The areas may overlap: when
 * the destination lies above the source, the last byte is copied first.
 */

void *func_00153748(void *to, const void *from, int count)
{
    char *out;
    const char *in;
    if (to <= from) {
        out = to;
        in = from;
        while (count--) *out++ = *in++;
    } else {
        out = (char *)to + count;
        in = (const char *)from + count;
        while (count--) *--out = *--in;
    }
    return to;
}
