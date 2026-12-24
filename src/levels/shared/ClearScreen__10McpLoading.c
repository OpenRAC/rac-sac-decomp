/* ClearScreen__10McpLoading -- 572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the screen with 32-pixel wide sprites whose red grows with each call,
 * and waits for the transfer. The top edge y stays 0 and is still added for
 * every sprite, as in the retail code.
 */

#define GS_PRIM 0x00
#define GS_RGBAQ 0x01
#define GS_XYZ2 0x05
#define GIF_AD 0x0E
#define GS_PRMODECONT 0x1A
#define GS_TEST_1 0x47

#define GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((unsigned long)(nloop) | ((unsigned long)(eop) << 15) | ((unsigned long)(pre) << 46) | \
     ((unsigned long)(prim) << 47) | ((unsigned long)(flg) << 58) | ((unsigned long)(nreg) << 60))
#define GS_SET_XYZ(x, y, z) ((unsigned long)(x) | ((unsigned long)(y) << 16) | ((unsigned long)(z) << 32))

typedef struct McpLoading {
    int initialized;                /* 0x000 */
    unsigned char unk_004;
    unsigned int width;             /* 0x008 */
    unsigned int height;            /* 0x00C */
    char pad_010[0x258];
    unsigned int offsetX;           /* 0x268 */
    unsigned int offsetY;           /* 0x26C */
} McpLoading;

typedef struct sceGifPacket {
    unsigned int *pCurrent;         /* 0x0 */
    unsigned int *pBase;            /* 0x4 */
    unsigned int *pDmaTag;          /* 0x8 */
    unsigned int *pGifTag;          /* 0xC */
} sceGifPacket;

typedef union GsColor {
    unsigned char c[8];
    unsigned long d;
} GsColor;

typedef struct PlatformGlobals {
    char pad_000[0x3E4];
    void *gifChannel;               /* 0x3E4 */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;
extern GsColor D_L01_0024D488;
extern unsigned char _10McpLoading$s_InInterupt;

extern int FlushCache(int operation);
extern int iFlushCache(int operation);
extern int sceGsSyncPath(int mode, int timeout);
extern void sceGifPkInit(sceGifPacket *packet, void *base);
extern void sceGifPkReset(sceGifPacket *packet);
extern void sceGifPkAddGsData(sceGifPacket *packet, unsigned long data);
extern int sceGifPkTerminate(sceGifPacket *packet);
extern int sceGifPkSize(sceGifPacket *packet);
extern int sceDmaSendN(void *channel, void *address, int size);

static __inline__ void FlushDataCache(void)
{
    if (_10McpLoading$s_InInterupt) {
        iFlushCache(0);
    } else {
        FlushCache(0);
    }
}

void ClearScreen__10McpLoading(McpLoading *self)
{
    sceGifPacket packet;
    unsigned int buffer[200];
    unsigned int step = 32;
    unsigned int x = 0;
    unsigned int y = 0;
    unsigned int count = self->width / step;
    unsigned int i;
    void *base;

    sceGifPkInit(&packet, buffer);
    sceGifPkReset(&packet);
    sceGifPkAddGsData(&packet, GIF_SET_TAG(count * 2 + 5, 1, 0, 0, 0, 1));
    sceGifPkAddGsData(&packet, GIF_AD);
    sceGifPkAddGsData(&packet, 1);
    sceGifPkAddGsData(&packet, GS_PRMODECONT);
    sceGifPkAddGsData(&packet, 0x30000);
    sceGifPkAddGsData(&packet, GS_TEST_1);
    sceGifPkAddGsData(&packet, 6);
    sceGifPkAddGsData(&packet, GS_PRIM);
    D_L01_0024D488.c[0] += 4;
    sceGifPkAddGsData(&packet, D_L01_0024D488.d);
    sceGifPkAddGsData(&packet, GS_RGBAQ);
    for (i = 0; i < count; i++) {
        sceGifPkAddGsData(&packet, GS_SET_XYZ((x << 4) + self->offsetX, (y << 4) + self->offsetY, 0));
        sceGifPkAddGsData(&packet, GS_XYZ2);
        x += step;
        sceGifPkAddGsData(&packet, GS_SET_XYZ((x << 4) + self->offsetX, (self->height << 4) + self->offsetY, 0));
        sceGifPkAddGsData(&packet, GS_XYZ2);
    }
    sceGifPkAddGsData(&packet, 0x70000);
    sceGifPkAddGsData(&packet, GS_TEST_1);
    sceGifPkTerminate(&packet);
    FlushDataCache();
    base = (void *)((unsigned int)packet.pBase & 0x0FFFFFFF);
    sceDmaSendN(gplatformGlobals.gifChannel, base, sceGifPkSize(&packet));
    sceGsSyncPath(0, 0);
}
