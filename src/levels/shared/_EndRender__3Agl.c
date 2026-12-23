/* _EndRender__3Agl -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the frame's two display lists, records their largest sizes, swaps the
 * frame buffers and sends the lists to the graphics hardware.
 */

/* A clear primitive of the double buffer; only its colour is named. */
typedef struct GsClear {
    char pad_00[0x20];
    unsigned char r, g, b, a;               /* 0x20 */
    char pad_24[0x3C];
} GsClear;

typedef struct GsDoubleBuffer {
    char pad_000[0x160];
    GsClear clear0;                         /* 0x160 */
    char pad_1C0[0x110];
    GsClear clear1;                         /* 0x2D0 */
    char pad_330[0xB4];
} GsDoubleBuffer;

typedef union PlatformFlags {
    int outputMode;
    struct {
        unsigned long low : 32;
        unsigned long f32 : 1;
        unsigned long f33 : 1;
        unsigned long progressive : 1;
        unsigned long f35 : 1;
        unsigned long hardwareReady : 1;
    } bits;
} PlatformFlags;

typedef struct PlatformGlobals {
    GsDoubleBuffer buffers;                 /* 0x000 */
    void *gifChannel;                       /* 0x3E4 */
    void *vif1Channel;                      /* 0x3E8 */
    char pad_3EC[0x4];
    void *vifBuffer[2];                     /* 0x3F0 */
    unsigned int vifBufferSize;             /* 0x3F8 */
    unsigned int vifHighWater;              /* 0x3FC */
    void *gifBuffer[2];                     /* 0x400 */
    unsigned int gifBufferSize;             /* 0x408 */
    unsigned int gifHighWater;              /* 0x40C */
    char pad_410[0x4];
    unsigned int vifList;                   /* 0x414 */
    unsigned int gifList;                   /* 0x418 */
    char pad_41C[0xC];
    unsigned char field_428;                /* 0x428 */
    unsigned char frame;                    /* 0x429 */
    char pad_42A[0x6];
    int field_430;                          /* 0x430 */
    int displayMode;                        /* 0x434 */
    PlatformFlags flags;                    /* 0x438 */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;

typedef struct sceGifPacket {
    unsigned int *pCurrent;                 /* 0x00 */
    unsigned int *pBase;                    /* 0x04 */
    unsigned int *pDmaTag;                  /* 0x08 */
    void *pGifTag;                          /* 0x0C */
} sceGifPacket;

typedef struct sceVif1Packet {
    unsigned int *pCurrent;                 /* 0x00 */
    unsigned int *pBase;                    /* 0x04 */
    unsigned int *pDmaTag;                  /* 0x08 */
    unsigned int *pVifCode;                 /* 0x0C */
} sceVif1Packet;

/* The packets under construction live in the scratchpad. */
#define GIF_PACKET ((sceGifPacket *)0x70000000)
#define VIF_PACKET ((sceVif1Packet *)0x70000010)
#define D_STAT (*(volatile unsigned int *)0x1000E010)
#define D_PCR (*(volatile unsigned int *)0x1000E020)

extern void sceGifPkEnd(sceGifPacket *packet, int a, int b, int c);
extern void sceGifPkTerminate(sceGifPacket *packet);
extern unsigned int sceGifPkSize(sceGifPacket *packet);
extern void sceVif1PkEnd(sceVif1Packet *packet, int a);
extern void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);
extern void sceVif1PkTerminate(sceVif1Packet *packet);
extern unsigned int sceVif1PkSize(sceVif1Packet *packet);
extern int FlushCache(int);
extern void sceDmaSend(void *channel, unsigned int tag);
extern void aglPs2WaitDrawDone__Fv(void);
extern void aglPs2SwapBuffers__Fv(void);
extern float aglPs2GetTimeDelta__Fv(void);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern char D_FE_0022650B;
extern const char D_FE_00129BB8[];
extern const char D_FE_0012B0E8[];
extern const char D_FE_0012B4D0[];

static __inline__ unsigned int Max(const unsigned int *a, unsigned int b)
{
    return b < *a ? *a : b;
}

void _EndRender__3Agl(void)
{
    unsigned int size;

    sceGifPkEnd(GIF_PACKET, 0, 0, 0);
    sceGifPkTerminate(GIF_PACKET);
    size = sceGifPkSize(GIF_PACKET) * 16;
    gplatformGlobals.gifHighWater = Max(&gplatformGlobals.gifHighWater, size);
    sceVif1PkEnd(VIF_PACKET, 0);
    sceVif1PkAddCode(VIF_PACKET, 0x13000000);
    sceVif1PkAddCode(VIF_PACKET, 0);
    sceVif1PkTerminate(VIF_PACKET);
    size = sceVif1PkSize(VIF_PACKET) * 16;
    gplatformGlobals.vifHighWater = Max(&gplatformGlobals.vifHighWater, size);
    FlushCache(0);
    if (!D_FE_0022650B) {
        D_FE_0022650B = 1;
        Printf__6ApeLogPCce(D_FE_00129BB8, D_FE_0012B0E8, 1511, D_FE_0012B4D0);
    }
    aglPs2WaitDrawDone__Fv();
    aglPs2SwapBuffers__Fv();
    D_PCR |= 2;
    D_STAT = 2;
    gplatformGlobals.vifList = (unsigned int)VIF_PACKET->pBase & 0x0FFFFFFF;
    gplatformGlobals.gifList = (unsigned int)GIF_PACKET->pBase & 0x0FFFFFFF;
    sceDmaSend(gplatformGlobals.gifChannel, gplatformGlobals.gifList);
    sceDmaSend(gplatformGlobals.vif1Channel, gplatformGlobals.vifList);
    aglPs2GetTimeDelta__Fv();
}
