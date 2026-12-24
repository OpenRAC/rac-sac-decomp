/* func_0012A910 -- 140 bytes.
 *
 * A function of the boot executable at 0x0012A910; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts 512 interleaved fixed-point values to 16-bit samples, clamped to
 * the range -32767 to 32767. The even values fill the first 256 samples of
 * the destination, the odd values the next 256.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/copytoflat256format.c.
 */

void func_0012A910(short *dst, int *src)
{
    short *dst2 = dst + 256;
    int highest = 0x03FFF7FF;
    int lowest = -0x03FFF800;
    int i = 255;
    int v;

    do {
        v = src[0];
        *dst++ = (v > highest) ? 0x7FFF : (v > lowest) ? (v >> 11) : -0x7FFF;
        v = src[1];
        *dst2++ = (v > highest) ? 0x7FFF : (v > lowest) ? (v >> 11) : -0x7FFF;
        src += 2;
    } while (--i >= 0);
}
