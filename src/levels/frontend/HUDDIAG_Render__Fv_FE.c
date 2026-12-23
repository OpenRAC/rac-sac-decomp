/* HUDDIAG_Render__Fv -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the dialog window with its text and, unless they are hidden, the
 * labels of its buttons: one centred label, or a help line with both.
 *
 * Adapted from rac-sac-decomp src/levels/frontend/HUDPROMQ_Render__Fv_FE.c.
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

extern int D_FE_000FB714;
extern int D_FE_000FB718;
extern unsigned int D_FE_000FB71C;
extern int D_FE_000FB724;
extern const char *D_FE_000FB72C;
extern const char *D_FE_000FB730;
extern int D_FE_000FB738;
extern int D_FE_000FB73C;
extern DialogLayout D_FE_000FB740[];
extern char D_FE_001B29E0[];
extern char D_FE_001B2A20[];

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
    if (D_FE_000FB718 && !D_FE_000FB738) {
        FADEOVERLAYOBJ_Render__FP12tFADEOVERLAY(D_FE_001B29E0);
        HUD_DrawScreenXY__FUiiiUiUif(D_FE_000FB740[D_FE_000FB73C].window, 0xEF, 0x87,
                                     D_FE_000FB740[D_FE_000FB73C].color, 0xFFFFFFFF, 0.0f);
        HUD_FontSetColor__FUi(0xFFFFFFFF);
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(D_FE_001B2A20);
        if (!D_FE_000FB724) {
            HUD_BoundingBox16 box;

            switch (D_FE_000FB71C) {
            case 2:
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_FE_000FB740[D_FE_000FB73C].label, &box, 0.0f);
                HUD_FontPrintCenterScaled__FssPCcff(GetCenterX__17HUD_BoundingBox16(&box),
                                                    box.bottom + D_FE_000FB714,
                                                    D_FE_000FB730, 0.9f, 0.9f);
                break;
            case 1:
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_FE_000FB740[D_FE_000FB73C].label, &box, 0.0f);
                HUD_FontPrintCenterScaled__FssPCcff(GetCenterX__17HUD_BoundingBox16(&box),
                                                    box.bottom + D_FE_000FB714,
                                                    D_FE_000FB72C, 0.9f, 0.9f);
                break;
            case 3:
            case 4:
            case 5:
            case 6: {
                const char *lines[3] = { D_FE_000FB72C, D_FE_000FB730, 0 };

                HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(&box, D_FE_000FB740[D_FE_000FB73C].firstButton,
                                                         D_FE_000FB740[D_FE_000FB73C].lastButton, 0.0f, 0.0f);
                box.top += D_FE_000FB714;
                box.bottom += D_FE_000FB714;
                HUD_SetUseEncodedTextColorTo__Fb(0);
                HUD_PrintHelpLineLeft__FPPCcP17HUD_BoundingBox16Pf(lines, &box, 0);
                HUD_SetUseEncodedTextColorTo__Fb(1);
                break;
            }
            }
        }
    }
}
