/* func_FE_081CA8 -- 628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the double buffered display and drawing environments with the
 * platform's frame and depth buffers. When the flicker filter is on, both read
 * circuits are enabled and blended one line apart; the plain display registers
 * are kept for the filter to restore.
 */

typedef struct GsPmode {
    unsigned int en1 : 1;
    unsigned int en2 : 1;
    unsigned int crtmd : 3;
    unsigned int mmod : 1;
    unsigned int amod : 1;
    unsigned int slbg : 1;
    unsigned int alp : 8;
    unsigned long pad_16 : 48;
} GsPmode;

typedef struct GsDispfb {
    unsigned int fbp : 9;
    unsigned int fbw : 6;
    unsigned int psm : 5;
    unsigned int pad_20 : 12;
    unsigned int dbx : 11;
    unsigned int dby : 11;
    unsigned long pad_54 : 10;
} GsDispfb;

typedef struct GsDisplay {
    unsigned int dx : 12;
    unsigned int dy : 11;
    unsigned int magh : 4;
    unsigned int magv : 2;
    unsigned int pad_29 : 3;
    unsigned int dw : 12;
    unsigned int dh : 11;
    unsigned long pad_55 : 9;
} GsDisplay;

typedef struct GsBufferReg {
    unsigned int bp : 9;           /* frame or depth buffer base */
    unsigned long pad_09 : 55;
} GsBufferReg;

typedef struct DispEnv {
    GsPmode pmode;                  /* 0x00 */
    unsigned long smode2;           /* 0x08 */
    GsDispfb dispfb;                /* 0x10 */
    GsDisplay display;              /* 0x18 */
    unsigned long bgcolor;          /* 0x20 */
} DispEnv;                          /* 0x28 */

typedef struct DrawEnv {
    GsBufferReg frame;              /* 0x00 */
    unsigned long frameAddr;        /* 0x08 */
    GsBufferReg zbuf;               /* 0x10 */
    char pad_18[0x68];
} DrawEnv;                          /* 0x80 */

typedef struct DBuffDc {
    DispEnv disp[2];                /* 0x000 */
    char giftag0[0x10];             /* 0x050 */
    DrawEnv draw01;                 /* 0x060 */
    DrawEnv draw02;                 /* 0x0E0 */
    char clear0[0x60];              /* 0x160 */
    char giftag1[0x10];             /* 0x1C0 */
    DrawEnv draw11;                 /* 0x1D0 */
    DrawEnv draw12;                 /* 0x250 */
    char clear1[0x60];              /* 0x2D0 */
} DBuffDc;                          /* 0x330 */

typedef struct PlatformGlobals {
    DBuffDc db;                     /* 0x000 */
    short framePsm;                 /* 0x330 */
    char pad_332[6];
    short depthPsm;                 /* 0x338 */
    char pad_33A[0x36];
    unsigned int frameAddr0;        /* 0x370 */
    char pad_374[0x18];
    unsigned int frameAddr1;        /* 0x38C */
    char pad_390[0x18];
    unsigned int depthAddr;         /* 0x3A8 */
} PlatformGlobals;

typedef struct AglGlobals {
    char pad_00[4];
    short width;                    /* 0x04 */
    short height;                   /* 0x06 */
} AglGlobals;

typedef struct FlickerFilter {
    GsDispfb dispfb0;               /* 0x00 */
    GsDisplay display0;             /* 0x08 */
    GsDispfb dispfb1;               /* 0x10 */
    GsDisplay display1;             /* 0x18 */
    unsigned char enabled;          /* 0x20 */
    unsigned char alpha;            /* 0x21 */
} FlickerFilter;

extern PlatformGlobals gplatformGlobals;
extern AglGlobals gaglGlobals;
extern FlickerFilter D_FE_00226B00;

extern void sceGsSetDefDBuffDc(DBuffDc *db, short psm, short w, short h, short ztest, short zpsm, short clear);
extern int FlushCache(int mode);

void func_FE_081CA8(int flush)
{
    unsigned int frame0;
    unsigned int frame1;
    unsigned int depth;

    sceGsSetDefDBuffDc(&gplatformGlobals.db, gplatformGlobals.framePsm, gaglGlobals.width, gaglGlobals.height,
                       3, gplatformGlobals.depthPsm, 1);

    frame0 = gplatformGlobals.frameAddr0 >> 11;
    frame1 = gplatformGlobals.frameAddr1 >> 11;
    depth = gplatformGlobals.depthAddr >> 11;
    gplatformGlobals.db.draw01.frame.bp = frame1;
    gplatformGlobals.db.draw01.zbuf.bp = depth;
    gplatformGlobals.db.draw02.frame.bp = frame1;
    gplatformGlobals.db.draw02.zbuf.bp = depth;
    gplatformGlobals.db.draw11.frame.bp = frame0;
    gplatformGlobals.db.draw11.zbuf.bp = depth;
    gplatformGlobals.db.draw12.frame.bp = frame0;
    gplatformGlobals.db.draw12.zbuf.bp = depth;
    gplatformGlobals.db.disp[0].dispfb.fbp = frame0;
    gplatformGlobals.db.disp[1].dispfb.fbp = frame1;

    if (D_FE_00226B00.enabled) {
        D_FE_00226B00.dispfb0 = gplatformGlobals.db.disp[0].dispfb;
        D_FE_00226B00.display0 = gplatformGlobals.db.disp[0].display;
        D_FE_00226B00.dispfb1 = gplatformGlobals.db.disp[1].dispfb;
        D_FE_00226B00.display1 = gplatformGlobals.db.disp[1].display;

        gplatformGlobals.db.disp[0].dispfb.dby = 1;
        gplatformGlobals.db.disp[0].display.dh = gplatformGlobals.db.disp[0].display.dh - 1;
        gplatformGlobals.db.disp[0].display.dx = gplatformGlobals.db.disp[0].display.dx + 4;
        gplatformGlobals.db.disp[0].pmode.alp = 0x80;
        gplatformGlobals.db.disp[0].pmode.en1 = 1;
        gplatformGlobals.db.disp[0].pmode.en2 = 1;
        gplatformGlobals.db.disp[1].dispfb.dby = 1;
        gplatformGlobals.db.disp[1].display.dh = gplatformGlobals.db.disp[1].display.dh - 1;
        gplatformGlobals.db.disp[1].display.dx = gplatformGlobals.db.disp[1].display.dx + 4;
        gplatformGlobals.db.disp[1].pmode.alp = 0x80;
        gplatformGlobals.db.disp[1].pmode.en1 = 1;
        gplatformGlobals.db.disp[1].pmode.en2 = 1;
        D_FE_00226B00.alpha = 0x80;
    }
    if (flush) {
        FlushCache(0);
    }
}
