/* HUDDIAG_Render__Fv -- 624 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the dialog window with its text and, unless they are hidden, the
 * labels of its buttons: one centred label, or a help line with both.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HUDPROMQ_Render__Fv_L01.c.
 */

typedef struct HUD_BoundingBox16 {
    int left;                               /* 0x00 */
    int top;                                /* 0x04 */
    int right;                              /* 0x08 */
    int bottom;                             /* 0x0C */
} HUD_BoundingBox16;

/* The widgets of one dialog layout. */
typedef struct DialogLayout {
    unsigned int window;                    /* 0x00 */
    unsigned int color;                     /* 0x04 */
    int field_08;                           /* 0x08 */
    unsigned int label;                     /* 0x0C */
    unsigned int firstButton;               /* 0x10 */
    unsigned int lastButton;                /* 0x14 */
} DialogLayout;

extern int D_L01_0026A46C;
extern int D_L01_0026A470;
extern unsigned int D_L01_0026A474;
extern int D_L01_0026A47C;
extern const char *D_L01_0026A484;
extern const char *D_L01_0026A488;
extern int D_L01_0026A490;
extern int D_L01_0026A494;
extern DialogLayout D_L01_0026A498[];
extern char D_L01_003AA5E0[];
extern char D_L01_003AA620[];

extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int mode);
extern void FADEOVERLAYOBJ_Render__FP12tFADEOVERLAY(void *overlay);
extern void HUD_DrawScreenXY__FUiiiUiUif(unsigned int widget, int x, int y, unsigned int color, unsigned int mask, float time);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(void *window);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);
extern int HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(HUD_BoundingBox16 *box, unsigned int first, unsigned int last, float time0, float time1);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern int HUD_PrintHelpLineLeft__FPPCcP17HUD_BoundingBox16Pf(const char **lines, HUD_BoundingBox16 *box, float *scale);

void HUDDIAG_Render__Fv(void)
{
    if (D_L01_0026A470 && !D_L01_0026A490) {
        SCRNQUICKSEL_RefreshNoQuickSelect__FUi(0x14);
        FADEOVERLAYOBJ_Render__FP12tFADEOVERLAY(D_L01_003AA5E0);
        HUD_DrawScreenXY__FUiiiUiUif(D_L01_0026A498[D_L01_0026A494].window, 0xEF, 0x87,
                                     D_L01_0026A498[D_L01_0026A494].color, 0xFFFFFFFF, 0.0f);
        HUD_FontSetColor__FUi(0xFFFFFFFF);
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(D_L01_003AA620);
        if (!D_L01_0026A47C) {
            HUD_BoundingBox16 box;

            switch (D_L01_0026A474) {
            case 2:
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_0026A498[D_L01_0026A494].label, &box, 0.0f);
                HUD_FontPrintCenterScaled__FssPCcff(GetCenterX__17HUD_BoundingBox16(&box),
                                                    box.bottom + D_L01_0026A46C,
                                                    D_L01_0026A488, 0.9f, 0.9f);
                break;
            case 1:
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_0026A498[D_L01_0026A494].label, &box, 0.0f);
                HUD_FontPrintCenterScaled__FssPCcff(GetCenterX__17HUD_BoundingBox16(&box),
                                                    box.bottom + D_L01_0026A46C,
                                                    D_L01_0026A484, 0.9f, 0.9f);
                break;
            case 3:
            case 4:
            case 5:
            case 6: {
                const char *lines[3] = { D_L01_0026A484, D_L01_0026A488, 0 };

                HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(&box, D_L01_0026A498[D_L01_0026A494].firstButton,
                                                         D_L01_0026A498[D_L01_0026A494].lastButton, 0.0f, 0.0f);
                box.top += D_L01_0026A46C;
                box.bottom += D_L01_0026A46C;
                HUD_SetUseEncodedTextColorTo__Fb(0);
                HUD_PrintHelpLineLeft__FPPCcP17HUD_BoundingBox16Pf(lines, &box, 0);
                HUD_SetUseEncodedTextColorTo__Fb(1);
                break;
            }
            }
        }
    }
}
