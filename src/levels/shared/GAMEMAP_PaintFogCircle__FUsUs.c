/* GAMEMAP_PaintFogCircle__FUsUs -- 608 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the fog in a circle around a map position, only over pixels that belong
 * to the same area as its centre.
 */

typedef struct tGAMEMAP_Memory {
    char pad_00000[0x20320];
    unsigned char controlBitmap[0x20000];   /* 0x20320 */
    unsigned int hiddenMapTexture;          /* 0x40320 */
    unsigned int revealMapTexture;          /* 0x40324 */
    char pad_40328[4];
    unsigned char *hiddenBitmap;            /* 0x4032C */
    unsigned char *revealBitmap;            /* 0x40330 */
    int waterColorIndex;                    /* 0x40334 */
    int secretColorIndex;                   /* 0x40338 */
} tGAMEMAP_Memory;

extern tGAMEMAP_Memory GAMEMAP_g_Memory;

extern unsigned char D_FE_001B2AC0[];

extern int GAMEMAP_IsMapValid__Fv(void);

enum {
    MAP_REVEAL,
    MAP_HIDDEN,
    MAP_CONTROL
};

static __inline__ unsigned char *GetMapBitmap(int type)
{
    switch (type) {
    case MAP_REVEAL:
        return GAMEMAP_g_Memory.revealBitmap;
    case MAP_HIDDEN:
        return GAMEMAP_g_Memory.hiddenBitmap;
    case MAP_CONTROL:
        return GAMEMAP_g_Memory.controlBitmap;
    }
    return 0;
}

static __inline__ int IsEven(unsigned short x)
{
    return !(x & 1);
}

/* Reads one 4-bit pixel of a map bitmap; the low nibble holds the odd column. */
static __inline__ unsigned int GetMapPixel(unsigned short x, unsigned short y, int type)
{
    if (x > 0x200 || y > 0x200) {
        return 0;
    } else {
        unsigned char *bitmap = GetMapBitmap(type);
        unsigned char mask = 0xF;
        int shift;

        if (bitmap == 0)
            return 0xFFFFFFFF;
        shift = IsEven(x) ? 4 : 0;
        mask <<= shift;
        x >>= 1;
        bitmap += (y << 8) + x;
        return (*bitmap & mask) >> shift;
    }
}

static __inline__ void ClearFogPixel(unsigned short x, unsigned short y)
{
    unsigned short row = y << 6;
    unsigned short index = x >> 3;

    index += row;
    D_FE_001B2AC0[index] |= 0x80 >> (x & 7);
}

void GAMEMAP_PaintFogCircle__FUsUs(unsigned short x, unsigned short y)
{
    short left;
    short top;
    short right;
    short bottom;
    unsigned int area;
    short dx;
    short dy;

    if (!GAMEMAP_IsMapValid__Fv())
        return;
    if (x > 0x200 || y > 0x200)
        return;
    left = -8;
    top = -8;
    right = 8;
    bottom = 8;
    area = GetMapPixel(x, y, MAP_CONTROL);
    if (y < 8)
        top = 0;
    else if (y > 0x1F8)
        bottom = 0x1F8;
    if (x < 8)
        left = 0;
    else if (x > 0x1F8)
        right = 0x1F8;

    for (dy = top; dy <= bottom; dy++) {
        unsigned short dy2 = dy * dy;

        for (dx = left; dx <= right; dx++) {
            unsigned int pixel = GetMapPixel(x + dx, y + dy, MAP_CONTROL);

            if (pixel != 0 && area == pixel) {
                unsigned short dx2 = dx * dx;

                if (dx2 + dy2 < 50)
                    ClearFogPixel(x + dx, y + dy);
            }
        }
    }
}
