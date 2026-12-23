/* aglPs2VramGetPixelAllocSize__FUiPUiT1 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rounds a texture size up to what its pixel format needs in video memory: the
 * smallest block, or a square of the longer side when that takes less.
 */

extern unsigned char D_FE_00108E90[];
extern unsigned char D_FE_00108EA0[];

static __inline__ unsigned int Max(unsigned int a, unsigned int b)
{
    return a < b ? b : a;
}

void aglPs2VramGetPixelAllocSize__FUiPUiT1(unsigned int format, unsigned int *width, unsigned int *height)
{
    int kind = 0;

    if (*width == *height || *width == *height * 2) {
        return;
    }
    switch (format) {
    case 0:
        kind = 1;
        break;
    case 1:
        kind = 2;
        break;
    case 2:
        kind = 3;
        break;
    case 19:
        kind = 5;
        break;
    case 20:
        kind = 6;
        break;
    case 10:
    case 50:
    case 58:
        kind = 4;
        break;
    }
    {
        unsigned int minWidth = D_FE_00108E90[kind];
        unsigned int minHeight = D_FE_00108EA0[kind];
        unsigned int w = *width;
        unsigned int h = *height;

        if (w < minWidth || h < minHeight) {
            unsigned int blockWidth = Max(w, minWidth);
            unsigned int blockHeight = Max(h, minHeight);
            unsigned int squareWidth = w;
            unsigned int squareHeight;

            if (squareWidth < h) {
                squareWidth = h;
            }
            squareHeight = h;
            if (squareHeight < w) {
                squareHeight = w;
            }

            if (blockWidth * blockHeight < squareWidth * squareHeight) {
                *width = blockWidth;
                *height = blockHeight;
            } else {
                *width = squareWidth;
                *height = squareHeight;
            }
        }
    }
}
