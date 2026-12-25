/* func_00133198 -- 108 bytes.
 *
 * A function of the boot executable at 0x00133198; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts fixed-point samples of 32 bits to unsigned 8-bit samples, clamped to
 * the range 0 to 255. The size of the source is given in bytes. Returns the
 * address after the last sample written.
 */

unsigned char *func_00133198(unsigned char *dst, int *src, unsigned int size)
{
    int *end = (int *)((char *)src + size);

    while (src < end) {
        int v = *src++;

        *dst++ = (v > 0x03FFF7FF) ? 255 : (v > -0x03FFF800) ? (v >> 19) - 128 : 0;
    }
    return dst;
}
