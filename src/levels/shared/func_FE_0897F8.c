/* func_FE_0897F8 -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decompresses a DXT1 image, which follows its 128-byte DDS header, block by
 * block into 32-bit pixels. Returns 0.
 */

typedef struct DXTColBlock {
    unsigned short col0;            /* 0x00 */
    unsigned short col1;            /* 0x02 */
    unsigned char row[4];           /* 0x04 */
} DXTColBlock;

extern void func_FE_089070(const DXTColBlock *block, unsigned int *colors);
extern void func_FE_089280(unsigned int *pixel, const DXTColBlock *block, int width,
                           const unsigned int *colors);

int func_FE_0897F8(const char *dds, int width, int height, unsigned int *dst)
{
    unsigned int colors[4];
    const DXTColBlock *block;
    unsigned int *pixel;
    int xblocks = width / 4;
    int yblocks = height / 4;
    int i;
    int j;

    for (j = 0; j < yblocks; j++) {
        block = (const DXTColBlock *)(dds + (j * xblocks * 8 + 0x80));
        for (i = 0; i < xblocks; i++, block++) {
            func_FE_089070(block, colors);
            pixel = dst + j * 4 * width + i * 4;
            func_FE_089280(pixel, block, width, colors);
        }
    }
    return 0;
}
