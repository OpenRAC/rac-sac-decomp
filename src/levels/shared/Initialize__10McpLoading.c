/* Initialize__10McpLoading -- 688 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the graphics hardware, sets up two 512x448 frame buffers for the
 * loading screen and fills in the viewport and projection values.
 */

#define PI 3.14159265f

typedef struct GsFrame {
    unsigned long FBP : 9;
    unsigned long rest : 55;
} GsFrame;

typedef struct GsZbuf {
    unsigned long ZBP : 9;
    unsigned long rest : 55;
} GsZbuf;

typedef struct sceGsDispEnv {
    unsigned long pmode;            /* 0x00 */
    unsigned long smode2;           /* 0x08 */
    GsFrame dispfb;                 /* 0x10 */
    unsigned long display;          /* 0x18 */
    unsigned long bgcolor;          /* 0x20 */
} sceGsDispEnv;

typedef struct sceGsDrawEnv1 {
    GsFrame frame1;                 /* 0x00 */
    unsigned long frame1addr;       /* 0x08 */
    GsZbuf zbuf1;                   /* 0x10 */
    unsigned long zbuf1addr;        /* 0x18 */
    unsigned long other[12];        /* 0x20 */
} sceGsDrawEnv1;

typedef struct sceGsDBuff {
    sceGsDispEnv disp[2];           /* 0x000 */
    unsigned long giftag0[2];       /* 0x050 */
    sceGsDrawEnv1 draw0;            /* 0x060 */
    unsigned long clear0[12];       /* 0x0E0 */
    unsigned long giftag1[2];       /* 0x140 */
    sceGsDrawEnv1 draw1;            /* 0x150 */
    unsigned long clear1[12];       /* 0x1D0 */
} sceGsDBuff;

typedef struct sceGsGParam {
    short interMode;                /* 0x0 */
    short outMode;                  /* 0x2 */
    short ffMode;                   /* 0x4 */
    short version;                  /* 0x6 */
    int (*vsyncCallback)(int);      /* 0x8 */
} sceGsGParam;

typedef struct McpLoading {
    int initialized;                /* 0x000 */
    unsigned char unk_004;
    unsigned int width;             /* 0x008 */
    unsigned int height;            /* 0x00C */
    sceGsDBuff buffers;             /* 0x010 */
    float minZ;                     /* 0x240 */
    float maxZ;                     /* 0x244 */
    int minDepth;                   /* 0x248 */
    int maxDepth;                   /* 0x24C */
    float centerX;                  /* 0x250 */
    float centerY;                  /* 0x254 */
    int centerXInt;                 /* 0x258 */
    int centerYInt;                 /* 0x25C */
    float screenWidth;              /* 0x260 */
    float screenHeight;             /* 0x264 */
    unsigned int offsetX;           /* 0x268 */
    unsigned int offsetY;           /* 0x26C */
    float fov;                      /* 0x270 */
    float aspect;                   /* 0x274 */
    float nearZ;                    /* 0x278 */
    float farZ;                     /* 0x27C */
    char texture[0x78];             /* 0x280 */
    int (*oldCallback)(int);        /* 0x2F8 */
} McpLoading;

typedef struct PlatformGlobals {
    char pad_000[0x438];
    unsigned long flags;            /* 0x438 */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;
extern unsigned char _12ApeRGBAConst$BLACK[];

extern void apePs2DmaInitialize__Fv(void);
extern void sceGsResetPath(void);
extern int sceDevVif0Reset(void);
extern int sceDevVu0Reset(void);
extern void sceGsResetGraph(int mode, int inter, int omode, int ffmode);
extern sceGsGParam *sceGsGetGParam(void);
extern int sceGsSyncVCallback(int (*callback)(int));
extern int VSyncHandler__10McpLoadingi(int cause);
extern void aglPs2ClearVRAM__FRC7ApeRGBA(const void *color);
extern void aglPs2InitGsRegisters__Fv(void);
extern int sceGsSetDefDBuff(sceGsDBuff *buffers, int psm, int w, int h, int ztest, int zpsm, int clear);

void Initialize__10McpLoading(McpLoading *self)
{
    self->initialized = 0;
    self->unk_004 = 0;
    self->width = 512;
    self->height = 448;
    gplatformGlobals.flags |= 1L << 35;
    apePs2DmaInitialize__Fv();
    sceGsResetPath();
    sceDevVif0Reset();
    sceDevVu0Reset();
    sceGsResetPath();
    sceGsResetGraph(0, 1, 2, 0);
    self->oldCallback = sceGsGetGParam()->vsyncCallback;
    sceGsSyncVCallback(VSyncHandler__10McpLoadingi);
    aglPs2ClearVRAM__FRC7ApeRGBA(_12ApeRGBAConst$BLACK);
    aglPs2InitGsRegisters__Fv();
    sceGsSetDefDBuff(&self->buffers, 0, 512, 448, 3, 0x3A, 1);
    self->buffers.draw0.frame1.FBP = 0x80;
    self->buffers.draw0.zbuf1.ZBP = 0x100;
    self->buffers.draw1.frame1.FBP = 0;
    self->buffers.draw1.zbuf1.ZBP = 0x100;
    self->buffers.disp[0].dispfb.FBP = 0;
    self->buffers.disp[1].dispfb.FBP = 0x80;
    self->minZ = 1.0f;
    self->maxZ = 65525.0f;
    self->minDepth = 1;
    self->maxDepth = 65525;
    self->centerX = 2048.0f;
    self->centerY = 2048.0f;
    self->centerXInt = 2048;
    self->centerYInt = 2048;
    self->screenWidth = (float)self->width;
    self->screenHeight = (float)self->height;
    self->offsetX = (4096 - (int)self->screenWidth) / 2 << 4;
    self->offsetY = (4096 - (int)self->screenHeight) / 2 << 4;
    self->fov = 65.0f * PI / 180.0f;
    self->aspect = (16.0f / 9.0f) / ((float)(int)self->width / (float)(int)self->height);
    self->nearZ = 1.0f;
    self->farZ = 100.0f;
    self->initialized = 1;
}
