/* func_00176C30 -- 884 bytes.
 *
 * sceGsSetDefDispEnv of the graphics library: fills a display environment for a pixel format,
 * a size and a position on the screen, as the television mode asks for: NTSC or PAL, both with
 * or without interlace, or 480 progressive lines.
 * Without interlace the enlargement and the width in clock units are first computed into two
 * variables that nothing reads; the display word writes both out again. The compiler drops the
 * two divisions, and only the choice of the registers shows them. No form without them matches.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/sceGsSetDefDispEnv.c.
 */

typedef struct {
    short interMode;
    short outMode;
    short ffMode;
    short version;
} GsGParam;
typedef struct {
    unsigned long pmode;
    unsigned long smode2;
    unsigned long dispfb;
    unsigned long display;
    unsigned long bgcolor;
} GsDispEnv;
extern GsGParam *func_00176740(void);
extern void func_00176C20(int, int *, int *, int *, int *);
extern int func_00176B80(void);
extern int func_00193810(const char *format, ...);
extern const char D_00203800[];

void func_00176C30(GsDispEnv *disp, short psm, short w, short h, short dx, short dy) {
    GsGParam *g_param;
    int dx1, dy1, dx2, dy2;
    short outMode;
    unsigned short interMode;

    g_param = func_00176740();
    if (g_param->outMode != 2 && g_param->outMode != 3 && func_00176B80() != 0) {
        func_00176C20(g_param->outMode, &dx1, &dy1, &dx2, &dy2);
    } else {
        dy2 = 0;
        dx2 = 0;
        dy1 = 0;
        dx1 = 0;
    }
    interMode = g_param->interMode;
    disp->pmode = 0x66;
    if (g_param->interMode != 0) {
        if (g_param->ffMode != 0) {
            disp->smode2 = 3;
        } else {
            disp->smode2 = 1;
        }
    } else {
        disp->smode2 = 2;
    }
    disp->dispfb = ((unsigned long)(psm & 0xF) << 15) |
                   ((unsigned long)(((w + 63) >> 6) & 0x3F) << 9);
    outMode = g_param->outMode;
    if (outMode == 2) {
        if ((short)interMode == 1) {
            int magh = (w + 2559) / w;
            unsigned long dxo = (unsigned long)dx1 + 636;
            disp->display = ((((unsigned long)(magh - 1) << 23) |
                            (((dx * magh + dxo) & 0xFFF) |
                             ((unsigned long)(g_param->ffMode ? (h << 1) - 1 : h - 1) << 44))) |
                            (((unsigned long)(dy + dy1 + 50) & 0xFFF) << 12)) |
                            ((unsigned long)(magh * w - 1) << 32);
        } else {
            int magh = (w + 2559) / w;
            int width = (w + 2559) / w * w;
            unsigned long dxo = (unsigned long)dx1 + 636;
            disp->display = ((((unsigned long)((w + 2559) / w - 1) << 23) |
                            (((dx * ((w + 2559) / w) + dxo) & 0xFFF) |
                             ((unsigned long)(h - 1) << 44))) |
                            (((unsigned long)(dy + dy1 + 25) & 0xFFF) << 12)) |
                            ((unsigned long)((w + 2559) / w * w - 1) << 32);
        }
    } else if (outMode == 3) {
        if ((short)interMode == 1) {
            int magh = (w + 2559) / w;
            unsigned long dxo = (unsigned long)dx1 + 656;
            disp->display = ((((unsigned long)(magh - 1) << 23) |
                            (((dx * magh + dxo) & 0xFFF) |
                             ((unsigned long)(g_param->ffMode ? (h << 1) - 1 : h - 1) << 44))) |
                            (((unsigned long)(dy + dy1 + 72) & 0xFFF) << 12)) |
                            ((unsigned long)(magh * w - 1) << 32);
        } else {
            int magh = (w + 2559) / w;
            int width = (w + 2559) / w * w;
            unsigned long dxo = (unsigned long)dx1 + 656;
            disp->display = ((((unsigned long)((w + 2559) / w - 1) << 23) |
                            (((dx * ((w + 2559) / w) + dxo) & 0xFFF) |
                             ((unsigned long)(h - 1) << 44))) |
                            (((unsigned long)(dy + dy1 + 36) & 0xFFF) << 12)) |
                            ((unsigned long)((w + 2559) / w * w - 1) << 32);
        }
    } else if (outMode == 0x50) {
        unsigned long dxo = (unsigned long)(dx * 2) + 232;
        disp->display = ((((unsigned long)(h - 1) << 44) |
                          ((((720 - w) / 2 * 2 + (unsigned long)dx1 + dxo) & 0xFFF) | 0x800000)) |
                         (((unsigned long)(dy + dy1 + 35) & 0xFFF) << 12)) |
                        ((unsigned long)(w * 2 - 1) << 32);
    } else {
        func_00193810(D_00203800);
    }
    disp->bgcolor = 0;
}
