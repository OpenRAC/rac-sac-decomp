/* sceGsSetDefDispEnv -- 884 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * sceGsSetDefDispEnv of the graphics library: fills a display environment for a pixel format,
 * a size and a position on the screen, as the television mode asks for: NTSC or PAL, both with
 * or without interlace, or 480 progressive lines.
 * Without interlace the enlargement and the width in clock units are first computed into two
 * variables that nothing reads; the display word writes both out again. The compiler drops the
 * two divisions, and only the choice of the registers shows them. No form without them matches.
 *
 * Adapted from OpenRAC/rac3-decomp, src/boot_elf/core/12C128.c, through
 * OpenRAC/rac4-decomp, src/core/001385A0.c (GPL-3.0).
 */

typedef struct {
    short inter;
    short omode;
    short ffmode;
    unsigned short version;
    int vsc;
    int vscid;
} GsParam;

typedef struct {
    unsigned long pmode;
    unsigned long smode2;
    unsigned long dispfb;
    unsigned long display;
    unsigned long bgcolor;
} DisplayEnvironment;

extern GsParam *sceGsGetGParam(void);
extern int scePrintf(const char *format, ...);
extern char D_FE_0013E180[];

void sceGsSetDefDispEnv(DisplayEnvironment *disp, short psm, short w, short h, short dx, short dy) {
    extern int func_FE_0C7380(void);
    extern void func_FE_0C7420(int, int *, int *, int *, int *);
    GsParam *gp;
    int dx1, dy1, dx2, dy2;
    short omode;
    unsigned short imode;

    gp = sceGsGetGParam();
    if (gp->omode != 2 && gp->omode != 3 && func_FE_0C7380() != 0) {
        func_FE_0C7420(gp->omode, &dx1, &dy1, &dx2, &dy2);
    } else {
        dy2 = 0;
        dx2 = 0;
        dy1 = 0;
        dx1 = 0;
    }
    imode = gp->inter;
    disp->pmode = 0x66;
    if (gp->inter != 0) {
        if (gp->ffmode != 0) {
            disp->smode2 = 3;
        } else {
            disp->smode2 = 1;
        }
    } else {
        disp->smode2 = 2;
    }
    disp->dispfb = ((unsigned long)(psm & 0xF) << 15) | ((unsigned long)(((w + 63) >> 6) & 0x3F) << 9);
    omode = gp->omode;
    if (omode == 2) {
        if ((short)imode == 1) {
            int magh = (w + 2559) / w;
            unsigned long dxo = (unsigned long)dx1 + 636;
            disp->display =
                ((((unsigned long)(magh - 1) << 23) |
                  (((dx * magh + dxo) & 0xFFF) | ((unsigned long)(gp->ffmode ? (h << 1) - 1 : h - 1) << 44))) |
                 (((unsigned long)(dy + dy1 + 50) & 0xFFF) << 12)) |
                ((unsigned long)(magh * w - 1) << 32);
        } else {
            int magh = (w + 2559) / w;
            int width = (w + 2559) / w * w;
            unsigned long dxo = (unsigned long)dx1 + 636;
            disp->display = ((((unsigned long)((w + 2559) / w - 1) << 23) |
                              (((dx * ((w + 2559) / w) + dxo) & 0xFFF) | ((unsigned long)(h - 1) << 44))) |
                             (((unsigned long)(dy + dy1 + 25) & 0xFFF) << 12)) |
                            ((unsigned long)((w + 2559) / w * w - 1) << 32);
        }
    } else if (omode == 3) {
        if ((short)imode == 1) {
            int magh = (w + 2559) / w;
            unsigned long dxo = (unsigned long)dx1 + 656;
            disp->display =
                ((((unsigned long)(magh - 1) << 23) |
                  (((dx * magh + dxo) & 0xFFF) | ((unsigned long)(gp->ffmode ? (h << 1) - 1 : h - 1) << 44))) |
                 (((unsigned long)(dy + dy1 + 72) & 0xFFF) << 12)) |
                ((unsigned long)(magh * w - 1) << 32);
        } else {
            int magh = (w + 2559) / w;
            int width = (w + 2559) / w * w;
            unsigned long dxo = (unsigned long)dx1 + 656;
            disp->display = ((((unsigned long)((w + 2559) / w - 1) << 23) |
                              (((dx * ((w + 2559) / w) + dxo) & 0xFFF) | ((unsigned long)(h - 1) << 44))) |
                             (((unsigned long)(dy + dy1 + 36) & 0xFFF) << 12)) |
                            ((unsigned long)((w + 2559) / w * w - 1) << 32);
        }
    } else if (omode == 0x50) {
        unsigned long dxo = (unsigned long)(dx * 2) + 232;
        disp->display =
            ((((unsigned long)(h - 1) << 44) | ((((720 - w) / 2 * 2 + (unsigned long)dx1 + dxo) & 0xFFF) | 0x800000)) |
             (((unsigned long)(dy + dy1 + 35) & 0xFFF) << 12)) |
            ((unsigned long)(w * 2 - 1) << 32);
    } else {
        scePrintf(D_FE_0013E180);
    }
    disp->bgcolor = 0;
}
