/* func_FE_039AF8 -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Packs the fog of the current map into a bit per pixel, or a bit per two pixels when
 * asked to halve it, and compresses the result into a buffer of 4096 bytes. Returns
 * the compressed size, or -1 when it does not fit.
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
    char pad_00[0x14];
    int size;                           /* 0x14 */
    char pad_18[0x08];
    unsigned char error;                /* 0x20 */
    char pad_21[0x0F];
} RLE_Data;

extern unsigned char D_FE_001BAAC0[0x4000];
extern void *memset(void *dst, int value, unsigned int size);
extern int GAMEMAP_GetFogPixel__FUsUs(unsigned short x, unsigned short y);
extern void RLE_InitCompress__FP8RLE_DataPUcT1Uil(RLE_Data *rle, unsigned char *src, unsigned char *dst, unsigned int size, long capacity);
extern int RLE_UpdateCompress__FP8RLE_DataUi(RLE_Data *rle, unsigned int count);

static __inline__ unsigned char *GetMapBitmap(int type)
{
    switch (type) {
    case 0:
        return GAMEMAP_g_Memory.revealBitmap;
    case 1:
        return GAMEMAP_g_Memory.hiddenBitmap;
    case 2:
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

/* Writes one bit of the packed fog, inside its limit. */
static __inline__ void SetBit(unsigned char *bits, unsigned int pos, int value)
{
    unsigned int byte = pos >> 3;
    int mask = pos & 7;

    mask = 1 << mask;
    if (byte < 0x4000) {
        if (value) {
            bits[byte] |= mask;
        } else {
            bits[byte] &= ~mask;
        }
    }
}

static __inline__ int IsCompressDone(RLE_Data *rle)
{
    return RLE_UpdateCompress__FP8RLE_DataUi(rle, 0x200) == 2;
}

int func_FE_039AF8(unsigned char *out, int halve)
{
    RLE_Data rle;
    unsigned int x;
    unsigned int y;
    unsigned int pos;
    unsigned int size;
    int done;
    unsigned char *bits = D_FE_001BAAC0;

    memset(bits, 0, 4);
    bits[0] = halve;
    pos = 1;
    for (y = 0; y < 0x200; y++) {
        for (x = 0; x < 0x200; x++) {
            if (GetMapPixel(x, y, 2)) {
                int cleared = GAMEMAP_GetFogPixel__FUsUs(x, y) != 0;

                if (halve) {
                    cleared |= GAMEMAP_GetFogPixel__FUsUs(x + 1, y) != 0;
                }
                SetBit(bits, pos, cleared);
                pos++;
                if (halve) {
                    x++;
                }
            }
        }
    }
    size = (pos >> 3) + 1;
    if (size >= 0x4000) {
        return -1;
    }
    RLE_InitCompress__FP8RLE_DataPUcT1Uil(&rle, bits, out, size, 0x1000);
    do {
        done = IsCompressDone(&rle);
    } while (!done);
    if (rle.error) {
        return -1;
    }
    return rle.size;
}
