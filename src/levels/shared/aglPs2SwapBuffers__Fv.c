/* aglPs2SwapBuffers__Fv -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for the vertical blank, points the display at the finished buffer
 * (or at the movie picture while one is shown) and swaps the draw buffers.
 */

typedef struct GsPmode {
    unsigned long long en1 : 1;
    unsigned long long en2 : 1;
    unsigned long long crtmd : 3;
    unsigned long long mmod : 1;
    unsigned long long amod : 1;
    unsigned long long slbg : 1;
    unsigned long long alp : 8;
    unsigned long long unused : 48;
} GsPmode;

typedef struct GsDisplayEnv {
    GsPmode pmode;                   /* 0x00 */
    unsigned long long smode2;       /* 0x08 */
    unsigned long long dispfb;       /* 0x10 */
    unsigned long long display;      /* 0x18 */
    unsigned long long bgcolor;      /* 0x20 */
} GsDisplayEnv;

typedef struct GsDrawEnv {
    char pad_00[0x20];
    unsigned long long xyoffset;     /* 0x20 */
    char pad_28[0x78];
    unsigned long long xyoffset2;    /* 0xA0 */
    char pad_A8[0xC8];
} GsDrawEnv;

typedef struct GsDoubleBuffer {
    GsDisplayEnv disp[2];            /* 0x000 */
    char pad_050[0x10];
    GsDrawEnv draw[2];               /* 0x060 */
} GsDoubleBuffer;

typedef struct PlatformGlobals {
    GsDoubleBuffer buffers;          /* 0x000 */
    char pad_340[0x28];
    int offsetX;                     /* 0x368 */
    int offsetY;                     /* 0x36C */
    char pad_370[0xB9];
    unsigned char bufferIndex;       /* 0x429 */
    unsigned int tickCur;            /* 0x42C */
    unsigned int tickPrev;           /* 0x430 */
    unsigned int syncInterval;       /* 0x434 */
} PlatformGlobals;

/* The picture shown on the first display circuit. */
typedef struct OverlayDisplay {
    unsigned long long dispfb0;      /* 0x00 */
    unsigned long long display0;     /* 0x08 */
    unsigned long long dispfb1;      /* 0x10 */
    unsigned long long display1;     /* 0x18 */
    unsigned char enabled;           /* 0x20 */
    unsigned char alpha;             /* 0x21 */
} OverlayDisplay;

typedef struct AglRenderSurface {
    char pad_00[0x20];
    union {                                  /* 0x20 */
        long long all;
        struct {
            unsigned long long unk_20 : 32;
            unsigned long long buffer : 1;
            unsigned long long unk_24 : 31;
        } bits;
    } flags;
} AglRenderSurface;

#define GS_DISPFB1 (*(volatile unsigned long long *)0x12000070)
#define GS_DISPLAY1 (*(volatile unsigned long long *)0x12000080)

#define GS_XYOFFSET(x, y) ((unsigned long long)(x) | ((unsigned long long)(y) << 32))

extern PlatformGlobals gplatformGlobals;
extern OverlayDisplay D_FE_00226B00;
extern AglRenderSurface *_20AglRenderSurfaceBase$s_pPrimary;

extern int sceGsSyncV(int mode);
extern int sceGsSyncPath(int mode, unsigned short timeout);
extern int sceGsSwapDBuffDc(GsDoubleBuffer *buffers, int index);

static __inline__ int GetBuffer(const AglRenderSurface *surface)
{
    return (surface->flags.all & (1LL << 32)) != 0;
}

void aglPs2SwapBuffers__Fv(void)
{
    AglRenderSurface *surface;
    GsDoubleBuffer *buffers;

    sceGsSyncV(0);
    if (gplatformGlobals.syncInterval >= 2 && gplatformGlobals.tickCur == gplatformGlobals.tickPrev + 1) {
        sceGsSyncV(0);
    }

    surface = _20AglRenderSurfaceBase$s_pPrimary;
    buffers = &gplatformGlobals.buffers;
    if (D_FE_00226B00.enabled) {
        unsigned long long offset = GS_XYOFFSET(gplatformGlobals.offsetX, gplatformGlobals.offsetY);

        if (gplatformGlobals.bufferIndex == 0) {
            buffers->disp[0].pmode.en1 = 1;
            buffers->disp[0].pmode.en2 = 1;
            buffers->disp[0].pmode.alp = D_FE_00226B00.alpha;
            buffers->draw[0].xyoffset = offset;
            buffers->draw[0].xyoffset2 = offset;
            GS_DISPLAY1 = D_FE_00226B00.display0;
            GS_DISPFB1 = D_FE_00226B00.dispfb0;
        } else {
            buffers->disp[1].pmode.en1 = 1;
            buffers->disp[1].pmode.en2 = 1;
            buffers->disp[1].pmode.alp = D_FE_00226B00.alpha;
            buffers->draw[1].xyoffset = offset;
            buffers->draw[1].xyoffset2 = offset;
            GS_DISPLAY1 = D_FE_00226B00.display1;
            GS_DISPFB1 = D_FE_00226B00.dispfb1;
        }
    } else if (gplatformGlobals.bufferIndex == 0) {
        buffers->disp[0].pmode.en1 = 0;
        buffers->disp[0].pmode.en2 = 1;
    } else {
        buffers->disp[1].pmode.en1 = 0;
        buffers->disp[1].pmode.en2 = 1;
    }

    sceGsSwapDBuffDc(buffers, gplatformGlobals.bufferIndex);
    sceGsSyncPath(0, 0);
    gplatformGlobals.bufferIndex ^= 1;
    surface->flags.bits.buffer = !GetBuffer(surface);
}
