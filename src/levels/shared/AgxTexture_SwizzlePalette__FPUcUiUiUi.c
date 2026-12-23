/* AgxTexture_SwizzlePalette__FPUcUiUiUi -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a palette in place to the layout the GS expects: 32-bit colours
 * get their alpha halved and, for 8-bit textures, their entries reordered;
 * 16-bit palettes are packed down from 32-bit colours.
 */

typedef struct ApeMemStack ApeMemStack;

extern ApeMemStack *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(ApeMemStack *self, unsigned int size);
extern void Free__11ApeMemStackPv(ApeMemStack *self, void *block);
extern void *memcpy(void *dst, const void *src, unsigned int size);

void AgxTexture_SwizzlePalette__FPUcUiUiUi(unsigned char *palette, unsigned int count,
                                           unsigned int bitsPerIndex, unsigned int format)
{
    unsigned int size = count * 4;
    unsigned char *copy = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), size);
    int r, g, b;

    memcpy(copy, palette, size);

    switch (format) {
    case 0:
        if (bitsPerIndex == 4) {
            unsigned char *dst = palette;
            unsigned char *src = copy;
            int n = count;

            while (n--) {
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst[3] = src[3] >> 1;
                src += 4;
                dst += 4;
            }
        } else {
            unsigned char *dst = palette;
            unsigned int i;

            for (i = 0; i < count; i++) {
                unsigned int index = ((i & 8) << 1) | ((i & 16) >> 1) | (i & ~24);
                unsigned char a;

                r = copy[index * 4 + 0];
                g = copy[index * 4 + 1];
                b = copy[index * 4 + 2];
                a = copy[index * 4 + 3] >> 1;
                dst[0] = r;
                dst[1] = g;
                dst[2] = b;
                dst[3] = a;
                dst += 4;
            }
        }
        break;
    case 2:
    case 10: {
        unsigned short *dst = (unsigned short *)palette;
        unsigned char *src = copy;
        int n = count;

        while (n--) {
            r = src[0];
            g = src[1];
            b = src[2];
            *dst++ = ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3);
            src += 4;
        }
        break;
    }
    }

    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), copy);
}
