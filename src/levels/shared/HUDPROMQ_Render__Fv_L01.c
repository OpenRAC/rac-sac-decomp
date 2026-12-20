/* HUDPROMQ_Render__Fv -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the prompt overlay and, while the prompt window is not suppressed,
 * the centred label for the selected entry.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D7930.c.
 */
typedef struct {
    int a;          /* +0x00 */
    int b;          /* +0x04 */
    int pad08;      /* +0x08 */
    int c;          /* +0x0C */
    int pad10[2];   /* +0x10 */
} HUDEntry;

struct HUDBox {
    char pad0[0xC];
    unsigned short h;   /* +0x0C */
    char pad0E[2];
};

extern int D_L01_0026A534;
extern int D_L01_0026A53C;
extern int D_L01_0026A554;
extern HUDEntry D_L01_0026A558[];
extern unsigned short D_L01_0026A530;
extern char *D_L01_0026A548;
extern char D_L01_003AA680[];
extern char D_L01_003AA6A0[];

extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int);
extern void FADEOVERLAYOBJ_Render__FP12tFADEOVERLAY(void *);
extern void HUD_DrawScreenXY__FUiiiUiUif(unsigned int, int, int, unsigned int, unsigned int, float);
extern void HUD_FontSetColor__FUi(unsigned int);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(void *);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int, struct HUDBox *, float);
extern int GetCenterX__17HUD_BoundingBox16(struct HUDBox *);
extern void HUD_FontPrintCenterScaled__FssPCcff(short, short, char *, float, float);

void HUDPROMQ_Render__Fv(void)
{
    struct HUDBox box;

    if (D_L01_0026A534) {
        SCRNQUICKSEL_RefreshNoQuickSelect__FUi(0x14);
        FADEOVERLAYOBJ_Render__FP12tFADEOVERLAY(D_L01_003AA680);
        HUD_DrawScreenXY__FUiiiUiUif(D_L01_0026A558[D_L01_0026A554].a, 0xEF, 0x87,
                                     D_L01_0026A558[D_L01_0026A554].b, 0xFFFFFFFF, 0.0f);
        HUD_FontSetColor__FUi(0xFFFFFFFFU);
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(D_L01_003AA6A0);
        if (!D_L01_0026A53C) {
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_0026A558[D_L01_0026A554].c, &box, 0.0f);
            HUD_FontPrintCenterScaled__FssPCcff(GetCenterX__17HUD_BoundingBox16(&box),
                                                (short)(box.h + D_L01_0026A530),
                                                D_L01_0026A548, 0.9f, 0.9f);
        }
    }
}
