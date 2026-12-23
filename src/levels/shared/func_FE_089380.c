/* func_FE_089380 -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decodes the explicit 4-bit alpha block of a DXT3 texture into the alpha of
 * a block of 4 by 4 pixels; alphaZero is the mask that clears a pixel's alpha.
 */

typedef struct Color8888 {
    unsigned char r;                /* 0x00 */
    unsigned char g;                /* 0x01 */
    unsigned char b;                /* 0x02 */
    unsigned char a;                /* 0x03 */
} Color8888;

typedef struct DXTAlphaBlockExplicit {
    short row[4];                   /* 0x00 */
} DXTAlphaBlockExplicit;

extern short DDSLittleShort__Fs(short x);

void func_FE_089380(unsigned int *pixel, const DXTAlphaBlockExplicit *block, int width,
                    unsigned int alphaZero)
{
    int row;
    int pix;
    unsigned short word;
    Color8888 color;

    color.b = color.g = color.r = 0;
    for (row = 0; row < 4; row++, pixel += width - 4) {
        word = DDSLittleShort__Fs(block->row[row]);
        for (pix = 0; pix < 4; pix++) {
            *pixel &= alphaZero;
            color.a = word & 0xF;
            color.a = color.a | (color.a << 4);
            *pixel |= *(unsigned int *)&color;
            word >>= 4;
            pixel++;
        }
    }
}
