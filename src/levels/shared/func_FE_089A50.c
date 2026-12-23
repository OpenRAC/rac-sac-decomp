/* func_FE_089A50 -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decompresses a block-compressed texture with interpolated alpha into 32-bit
 * pixels: every 4x4 block is an alpha block followed by a colour block.
 */

typedef struct Color8888 {
    unsigned char r;                    /* 0x00 */
    unsigned char g;                    /* 0x01 */
    unsigned char b;                    /* 0x02 */
    unsigned char a;                    /* 0x03 */
} Color8888;

extern void func_FE_089070(unsigned short *block, Color8888 *colors);
extern void func_FE_089280(unsigned int *pixels, unsigned short *block, int width, Color8888 *colors);
extern void func_FE_089448(unsigned int *pixels, unsigned short *alphaBlock, int width, unsigned int alphaZero);

int func_FE_089A50(unsigned char *file, int width, int height, unsigned int *pixels)
{
    int xBlocks = width / 4;
    int yBlocks = height / 4;
    Color8888 colors[4];
    unsigned int alphaZero;
    unsigned short *block;
    unsigned short *alphaBlock;
    unsigned int *out;
    int i;
    int j;

    colors[0].a = 0;
    colors[0].r = 0xFF;
    colors[0].g = 0xFF;
    colors[0].b = 0xFF;
    alphaZero = *(unsigned int *)&colors[0];
    for (j = 0; j < yBlocks; j++) {
        block = (unsigned short *)(file + 0x80 + j * xBlocks * 16);
        for (i = 0; i < xBlocks; i++) {
            alphaBlock = block;
            block += 4;
            out = pixels + (j * 4) * width + i * 4;
            func_FE_089070(block, colors);
            func_FE_089280(out, block, width, colors);
            block += 4;
            func_FE_089448(out, alphaBlock, width, alphaZero);
        }
    }
    return 0;
}
