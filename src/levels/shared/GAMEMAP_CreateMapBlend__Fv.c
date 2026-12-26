/* GAMEMAP_CreateMapBlend__Fv -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rebuilds the visible map: marks the secret spots of the reveal map when the
 * player owns the map gadget, and every pixel already cleared of fog.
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

extern int GAMEMAP_IsMapValid__Fv(void);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int GAMEMAP_GetFogPixel__FUsUs(unsigned short x, unsigned short y);
extern void GAMEMAP_SetMapPixelTexture__FUsUsUi17eGAMEMAP_MAP_TYPE(unsigned short x, unsigned short y,
                                                                unsigned int color, int type);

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

int GAMEMAP_CreateMapBlend__Fv(void)
{
    int hasGadget;
    unsigned short x;
    unsigned short y;

    if (!GAMEMAP_IsMapValid__Fv())
        return 0;
    hasGadget = GADGET_PlayerHasGadget__FUi(0x22);
    for (y = 0; y < 0x200; y++) {
        for (x = 0; x < 0x200; x++) {
            unsigned char fog = GAMEMAP_GetFogPixel__FUsUs(x, y);
            unsigned int color = GetMapPixel(x, y, MAP_REVEAL);

            if (hasGadget && color == GAMEMAP_g_Memory.secretColorIndex)
                GAMEMAP_SetMapPixelTexture__FUsUsUi17eGAMEMAP_MAP_TYPE(x, y, 10, MAP_HIDDEN);
            if (fog)
                GAMEMAP_SetMapPixelTexture__FUsUsUi17eGAMEMAP_MAP_TYPE(x, y, 9, MAP_HIDDEN);
        }
    }
    return 1;
}
