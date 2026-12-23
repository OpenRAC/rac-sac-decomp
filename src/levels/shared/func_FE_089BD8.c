/* func_FE_089BD8 -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the pixels of an uncompressed 32-bit DDS image, which follow its
 * 128-byte header, to the destination. Returns 0.
 */

static __inline__ void CopyByte(unsigned char **dst, const unsigned char **src)
{
    **dst = **src;
    (*dst)++;
    (*src)++;
}

int func_FE_089BD8(const unsigned char *dds, int width, int height, unsigned char *dst)
{
    const unsigned char *src = dds + 0x80;
    int x;
    int y;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            CopyByte(&dst, &src);
            CopyByte(&dst, &src);
            CopyByte(&dst, &src);
            CopyByte(&dst, &src);
        }
    }
    return 0;
}
