/* func_001201C0 -- 144 bytes.
 *
 * A function of the boot executable at 0x001201C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Computes nine buffer sizes from one size. Each is a fraction or multiple of
 * it plus 512 or 1024 bytes, rounded up to a multiple of four. The shifts up
 * and back down that nearly cancel each other are performed by the retail code
 * as well.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/ExpandBundleSizes.c.
 */

static inline unsigned int padded_size(unsigned int size, unsigned int overhead)
{
    return (size + overhead + 3u) & ~3u;
}

void func_001201C0(unsigned int sizes[9], unsigned int size)
{
    unsigned int eighth = size >> 3;

    sizes[0] = padded_size(eighth, 0x200u);
    sizes[1] = padded_size(size >> 4, 0x200u);
    sizes[2] = padded_size((eighth << 9) >> 3, 0x200u);
    sizes[3] = padded_size((eighth << 6) >> 3, 0x200u);
    sizes[4] = sizes[0];
    sizes[5] = sizes[0];
    sizes[6] = padded_size((eighth << 4) >> 3, 0x400u);
    sizes[7] = sizes[6];
    sizes[8] = padded_size(((eighth * 48u) << 3) >> 3, 0x200u);
}
