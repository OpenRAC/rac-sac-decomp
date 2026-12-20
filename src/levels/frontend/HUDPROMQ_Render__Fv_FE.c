/* HUDPROMQ_Render__Fv -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the prompt overlay and, while the prompt window is not suppressed,
 * the centred label for the selected entry.
 *
 * Adapted from rac5-sm-decomp src/levels/frontend/FRONTEND_015788.c.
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

extern int D_FE_000FC82C;
extern int D_FE_000FC834;
extern int D_FE_000FC84C;
extern HUDEntry D_FE_000FC850[];
extern unsigned short D_FE_000FC828;
extern char *D_FE_000FC840;
extern char D_FE_001BEAC0[];
extern char D_FE_001BEAE0[];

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

    if (D_FE_000FC82C) {
        FADEOVERLAYOBJ_Render__FP12tFADEOVERLAY(D_FE_001BEAC0);
        HUD_DrawScreenXY__FUiiiUiUif(D_FE_000FC850[D_FE_000FC84C].a, 0xEF, 0x87,
                                     D_FE_000FC850[D_FE_000FC84C].b, 0xFFFFFFFF, 0.0f);
        HUD_FontSetColor__FUi(0xFFFFFFFFU);
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(D_FE_001BEAE0);
        if (!D_FE_000FC834) {
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_FE_000FC850[D_FE_000FC84C].c, &box, 0.0f);
            HUD_FontPrintCenterScaled__FssPCcff(GetCenterX__17HUD_BoundingBox16(&box),
                                                (short)(box.h + D_FE_000FC828),
                                                D_FE_000FC840, 0.9f, 0.9f);
        }
    }
}
