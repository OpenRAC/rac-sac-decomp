/* _Initialize__3Agl -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the graphics hardware once, allocates the two pairs of display list
 * buffers and creates the primary render target.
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
    unsigned long all;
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

#define PLATFORM_PROGRESSIVE (1LL << 34)
#define PLATFORM_KEEP_HARDWARE (1LL << 35)
#define PLATFORM_HARDWARE_READY (1LL << 36)

extern PlatformGlobals gplatformGlobals;

typedef struct AglGlobals {
    char pad_00[0x10];
    float aspect;                           /* 0x10 */
    char pad_14[0xC];
    char pad_20[0x10];
    int field_30;                           /* 0x30 */
    char pad_34[0x2C];
    int gifBufferSize;                      /* 0x60 */
    int vifBufferSize;                      /* 0x64 */
} AglGlobals;

extern AglGlobals gaglGlobals;

typedef struct VideoState {
    char pad_00[0x20];
    unsigned char active;                   /* 0x20 */
} VideoState;

extern VideoState D_FE_00226B00;
extern void apePs2DmaInitialize__Fv(void);
extern void sceGsResetPath(void);
extern void sceDevVif0Reset(void);
extern void sceDevVu0Reset(void);
extern void apePs2StoreGP__Fv(void);
extern void aglPs2VU0Initialize__Fv(void);
extern void aglPs2VU1Initialize__Fv(void);
extern void aglPs2ResetGS__Fv(void);
extern void aglPs2GetVideoMode__Fv(void);
extern void aglPs2CreatePrimaryRenderTarget__Fv(void);
extern void *apePs2MemMalloc__FUiUi10ApeMemPoolb(unsigned int alignment, unsigned int bytes, int pool, int useReserve);

#define AT_LEAST_ZERO(n) ((n) > -1 ? (n) : 0)

int _Initialize__3Agl(void)
{
    unsigned int i;

    gplatformGlobals.flags.outputMode = (gplatformGlobals.flags.all & PLATFORM_PROGRESSIVE) ? 3 : 2;
    if (!(gplatformGlobals.flags.all & PLATFORM_KEEP_HARDWARE)) {
        if (!(gplatformGlobals.flags.all & PLATFORM_HARDWARE_READY)) {
            gplatformGlobals.flags.all |= PLATFORM_HARDWARE_READY;
            apePs2DmaInitialize__Fv();
            sceGsResetPath();
            sceDevVif0Reset();
            sceDevVu0Reset();
            apePs2StoreGP__Fv();
            aglPs2VU0Initialize__Fv();
            aglPs2VU1Initialize__Fv();
            aglPs2ResetGS__Fv();
        }
    }
    gplatformGlobals.frame = 0;
    gplatformGlobals.field_428 = 0;
    gplatformGlobals.field_430 = 0;
    gplatformGlobals.vifBufferSize = gaglGlobals.vifBufferSize != 0 ? AT_LEAST_ZERO(gaglGlobals.vifBufferSize) : 0x99000;
    gplatformGlobals.vifHighWater = 0;
    gplatformGlobals.gifBufferSize = gaglGlobals.gifBufferSize != 0 ? AT_LEAST_ZERO(gaglGlobals.gifBufferSize) : 0x400;
    gplatformGlobals.gifHighWater = 0;
    for (i = 0; i < 2; i++) {
        gplatformGlobals.vifBuffer[i] = apePs2MemMalloc__FUiUi10ApeMemPoolb(64, gplatformGlobals.vifBufferSize, 0, 0);
        gplatformGlobals.gifBuffer[i] = apePs2MemMalloc__FUiUi10ApeMemPoolb(64, gplatformGlobals.gifBufferSize, 0, 0);
    }
    D_FE_00226B00.active = 1;
    aglPs2GetVideoMode__Fv();
    aglPs2CreatePrimaryRenderTarget__Fv();
    return 1;
}
