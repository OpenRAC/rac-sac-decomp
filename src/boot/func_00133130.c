/* func_00133130 -- 100 bytes.
 *
 * A function of the boot executable at 0x00133130; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts fixed-point samples of 32 bits to 16-bit samples, clamped to the
 * range -32767 to 32767. The size of the source is given in bytes. Returns the
 * address after the last sample written.
 */

short *func_00133130(short *dst, int *src, unsigned int size)
{
    int *end = (int *)((char *)src + size);

    while (src < end) {
        int v = *src++;

        *dst++ = (v > 0x03FFF7FF) ? 0x7FFF : (v > -0x03FFF800) ? (v >> 11) : -0x7FFF;
    }
    return dst;
}
