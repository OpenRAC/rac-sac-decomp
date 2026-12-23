/* GAMEMAP_DecompressFog__FUiUi -- 588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unpacks the saved fog of a level and spreads its bits over the walkable pixels
 * of the map. The first bit tells whether one bit stands for two pixels.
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

typedef struct RLE_Data {
    char pad_00[0x20];
    unsigned char error;        /* 0x20 */
    char pad_21[0xF];
} RLE_Data;

typedef struct GlobalVars {
    char pad_0000[0xF00];
    unsigned char mapFog[14][0x1000];   /* 0x0F00 */
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned char D_FE_001B2AC0[];

extern int GAMEMAP_ThisLevelHasMaps__FUi(unsigned int level);
extern int GAMEMAP_GetFogLevelMultiplier__FUiUi(unsigned int level, unsigned int map);
extern void *memset(void *dst, int value, unsigned int size);
extern void RLE_InitDecompress__FP8RLE_DataPUcT1l(RLE_Data *rle, unsigned char *src, unsigned char *dst, long size);
extern int RLE_UpdateDecompress__FP8RLE_DataUi(RLE_Data *rle, unsigned int count);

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

static __inline__ void SetFogPixel(unsigned short x, unsigned short y, int cleared)
{
    unsigned short row = y << 6;
    unsigned short index;
    unsigned char bit = 7 - (x & 7);

    x >>= 3;
    index = x + row;
    cleared <<= bit;
    D_FE_001B2AC0[index] = (D_FE_001B2AC0[index] & ~(1 << bit)) | cleared;
}

static __inline__ int IsDecompressDone(RLE_Data *rle)
{
    return RLE_UpdateDecompress__FP8RLE_DataUi(rle, 0x200) == 2;
}

int GAMEMAP_DecompressFog__FUiUi(unsigned int level, unsigned int map)
{
    unsigned char bits[0x8000];
    RLE_Data rle;
    unsigned int x;
    unsigned int y;
    unsigned int pos;
    int paired;
    int done;
    unsigned int slot;

    if (!GAMEMAP_ThisLevelHasMaps__FUi(level))
        return 0;
    slot = GAMEMAP_GetFogLevelMultiplier__FUiUi(level, map);
    memset(bits, 0, sizeof(bits));
    RLE_InitDecompress__FP8RLE_DataPUcT1l(&rle, pGV->mapFog[slot], bits, sizeof(bits));
    do {
        done = IsDecompressDone(&rle);
    } while (!done);
    if (rle.error)
        return 0;

    paired = bits[0] & 1;
    pos = 1;
    for (y = 0; y < 0x200; y++) {
        for (x = 0; x < 0x200; x++) {
            if (GetMapPixel(x, y, MAP_CONTROL)) {
                unsigned int byte = pos >> 3;
                int mask = 1 << (pos & 7);

                if (byte < 0x4000) {
                    int cleared = (bits[byte] & mask) != 0;

                    SetFogPixel(x, y, cleared);
                    if (paired) {
                        SetFogPixel(x + 1, y, cleared);
                        x++;
                    }
                }
                pos++;
            }
        }
    }
    return 1;
}
