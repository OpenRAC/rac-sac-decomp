/* _Shutdown__3Agl -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blanks both frame buffers, shows each of them once and puts the graphics
 * synthesizer and the DMA controller back into their reset state.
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
extern int FlushCache(int);
extern int sceGsSyncPath(int mode, int timeout);
extern int sceGsSyncV(int mode);
extern int sceGsSwapDBuffDc(GsDoubleBuffer *buffers, int id);
extern void sceGsResetPath(void);
extern void sceGsResetGraph(short mode, short interlace, short output, short field);
extern int sceGsSyncVCallback(int (*callback)(int));
extern void apePs2DmaSetCompletionCB__FUiPFi_i(unsigned int channel, int (*callback)(int));
extern void apePs2DmaSetInterupt__FUiPFi_i(unsigned int channel, int (*callback)(int));
extern int sceDmaReset(int mode);

static __inline__ void ShowNextBuffer(void)
{
    sceGsSyncPath(0, 0);
    sceGsSyncV(0);
    sceGsSwapDBuffDc(&gplatformGlobals.buffers, gplatformGlobals.frame);
    gplatformGlobals.frame ^= 1;
}

int _Shutdown__3Agl(void)
{
    gplatformGlobals.buffers.clear0.r = gplatformGlobals.buffers.clear1.r = 0;
    gplatformGlobals.buffers.clear0.g = gplatformGlobals.buffers.clear1.g = 0;
    gplatformGlobals.buffers.clear0.b = gplatformGlobals.buffers.clear1.b = 0;
    FlushCache(0);
    ShowNextBuffer();
    ShowNextBuffer();
    sceGsSyncPath(0, 0);
    sceGsResetPath();
    sceGsResetGraph(1, 1, gplatformGlobals.flags.outputMode, 0);
    sceGsSyncVCallback(0);
    apePs2DmaSetCompletionCB__FUiPFi_i(1, 0);
    apePs2DmaSetInterupt__FUiPFi_i(1, 0);
    sceDmaReset(1);
    return 1;
}
