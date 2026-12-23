/* RenderTestQuad__10McpLoading -- 736 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a small square that bounces around the screen and changes colour each
 * time it hits an edge.
 */

typedef unsigned long u64;

typedef struct sceGifPacket {
    unsigned int *pCurrent;         /* 0x00 */
    unsigned int *pBase;            /* 0x04 */
    unsigned int *pDmaTag;          /* 0x08 */
    unsigned int *pGifTag;          /* 0x0C */
} sceGifPacket;

typedef union GsColor {
    struct {
        unsigned char r;            /* 0x00 */
        unsigned char g;            /* 0x01 */
        unsigned char b;            /* 0x02 */
        unsigned char a;            /* 0x03 */
        float q;                    /* 0x04 */
    } c;
    u64 all;
} GsColor;

typedef struct PlatformGlobals {
    char pad_000[0x3E4];
    struct sceDmaChan *gifChannel;  /* 0x3E4 */
} PlatformGlobals;

typedef struct McpLoading {
    int active;                     /* 0x000 */
    unsigned char field;            /* 0x004 */
    char pad_005[3];
    unsigned int width;             /* 0x008 */
    unsigned int height;            /* 0x00C */
    char pad_010[0x258];
    unsigned int offsetX;           /* 0x268 */
    unsigned int offsetY;           /* 0x26C */
} McpLoading;

#define QUAD_SIZE 32

#define GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(pre) << 46) | ((u64)(prim) << 47) \
     | ((u64)(flg) << 58) | ((u64)(nreg) << 60))
#define GS_SET_XYZ(x, y, z) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))

#define GIF_AD 0x0E
#define GS_PRIM 0x00
#define GS_RGBAQ 0x01
#define GS_XYZ2 0x05
#define GS_PRMODECONT 0x1A
#define GS_TEST_1 0x47

extern PlatformGlobals gplatformGlobals;
extern unsigned char _10McpLoading$s_InInterupt;

/* Position, velocity and colour of the square. */
extern unsigned int D_L01_0024D470;
extern unsigned int D_L01_0024D474;
extern int D_L01_0024D478;
extern int D_L01_0024D47C;
extern GsColor D_L01_0024D480;

extern void sceGifPkInit(sceGifPacket *packet, void *base);
extern void sceGifPkReset(sceGifPacket *packet);
extern void sceGifPkCnt(sceGifPacket *packet, unsigned int opt1, unsigned int opt2,
                        unsigned int flag);
extern void sceGifPkAddGsData(sceGifPacket *packet, u64 data);
extern void sceGifPkEnd(sceGifPacket *packet, unsigned int opt1, unsigned int opt2,
                        unsigned int flag);
extern unsigned int sceGifPkTerminate(sceGifPacket *packet);
extern int FlushCache(int mode);
extern int iFlushCache(int mode);
extern void sceDmaSend(struct sceDmaChan *channel, void *tag);
extern int sceGsSyncPath(int mode, int timeout);

void RenderTestQuad__10McpLoading(McpLoading *self)
{
    sceGifPacket packet;
    char buffer[0x320] __attribute__((aligned(16)));
    void *base = buffer;
    unsigned int quads = 1;
    unsigned int i;

    D_L01_0024D470 += D_L01_0024D478;
    D_L01_0024D474 += D_L01_0024D47C;
    if (D_L01_0024D470 == 0 || D_L01_0024D470 >= self->width - QUAD_SIZE) {
        D_L01_0024D478 = -D_L01_0024D478;
        D_L01_0024D480.c.r = ~D_L01_0024D480.c.r;
    }
    if (D_L01_0024D474 == 0 || D_L01_0024D474 >= self->height - QUAD_SIZE) {
        D_L01_0024D47C = -D_L01_0024D47C;
        D_L01_0024D480.c.g = ~D_L01_0024D480.c.g;
    }

    sceGifPkInit(&packet, base);
    sceGifPkReset(&packet);
    sceGifPkCnt(&packet, 0, 0, 0);
    sceGifPkAddGsData(&packet, GIF_SET_TAG(quads * 2 + 5, 1, 0, 0, 0, 1));
    sceGifPkAddGsData(&packet, GIF_AD);
    sceGifPkAddGsData(&packet, 1);
    sceGifPkAddGsData(&packet, GS_PRMODECONT);
    sceGifPkAddGsData(&packet, 0x30000);
    sceGifPkAddGsData(&packet, GS_TEST_1);
    sceGifPkAddGsData(&packet, 6);
    sceGifPkAddGsData(&packet, GS_PRIM);
    sceGifPkAddGsData(&packet, D_L01_0024D480.all);
    sceGifPkAddGsData(&packet, GS_RGBAQ);
    for (i = 0; i < quads; i++) {
        sceGifPkAddGsData(&packet, GS_SET_XYZ((D_L01_0024D470 << 4) + self->offsetX,
                                              (D_L01_0024D474 << 4) + self->offsetY, 0));
        sceGifPkAddGsData(&packet, GS_XYZ2);
        sceGifPkAddGsData(&packet, GS_SET_XYZ(((D_L01_0024D470 + QUAD_SIZE) << 4) + self->offsetX,
                                              ((D_L01_0024D474 + QUAD_SIZE) << 4) + self->offsetY, 0));
        sceGifPkAddGsData(&packet, GS_XYZ2);
    }
    sceGifPkAddGsData(&packet, 0x70000);
    sceGifPkAddGsData(&packet, GS_TEST_1);
    sceGifPkEnd(&packet, 0, 0, 0);
    sceGifPkTerminate(&packet);

    if (_10McpLoading$s_InInterupt)
        iFlushCache(0);
    else
        FlushCache(0);
    sceDmaSend(gplatformGlobals.gifChannel, (void *)((unsigned int)packet.pBase & 0x0FFFFFFF));
    sceGsSyncPath(0, 0);
}
