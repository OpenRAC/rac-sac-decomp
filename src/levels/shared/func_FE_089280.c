/* func_FE_089280 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decodes the 2-bit indices of a DXT color block into a block of 4 by 4
 * pixels, using the four colors of the block.
 */

typedef struct RowTable {
    int value[4];                   /* 0x00 */
} RowTable;

typedef struct DXTColBlock {
    unsigned short col0;            /* 0x00 */
    unsigned short col1;            /* 0x02 */
    unsigned char row[4];           /* 0x04 */
} DXTColBlock;

extern const RowTable D_FE_0012BEE0;
extern const RowTable D_FE_0012BEF0;

/* Writes one decoded pixel and moves on to the next. */
#define PUT_PIXEL(color) \
    *pixel++ = (color)

void func_FE_089280(unsigned int *pixel, const DXTColBlock *block, int width,
                    const unsigned int *colors)
{
    RowTable masks = D_FE_0012BEE0;
    RowTable shift = D_FE_0012BEF0;
    unsigned int bits;
    int r;
    int n;

    for (r = 0; r < 4; r++, pixel += width - 4) {
        for (n = 0; n < 4; n++) {
            bits = block->row[r] & masks.value[n];
            bits >>= shift.value[n];
            switch (bits) {
            case 0:
                PUT_PIXEL(colors[0]);
                break;
            case 1:
                PUT_PIXEL(colors[1]);
                break;
            case 2:
                PUT_PIXEL(colors[2]);
                break;
            case 3:
                PUT_PIXEL(colors[3]);
                break;
            default:
                pixel++;
                break;
            }
        }
    }
}
