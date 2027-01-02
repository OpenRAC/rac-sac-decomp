/* SCRNAUDIOVIS_Render__Fv -- 776 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the pause menu, then the two audio level meters with their labels
 * and the help line.
 *
 * Adapted from rac5-sm-decomp src/levels/frontend/FRONTEND_01BFE8.c.
 */

typedef struct HUD_BoundingBox16 {
    int x0;     /* 0x0 */
    int y0;     /* 0x4 */
    int x1;     /* 0x8 */
    int y1;     /* 0xC */
} HUD_BoundingBox16;

typedef struct HelpLine {
    unsigned int v[4];
} HelpLine;

typedef struct AudioVisGV {
    char pad_00[0x1C];
    int value1C;    /* 0x1C */
    int value20;    /* 0x20 */
} AudioVisGV;

extern AudioVisGV *pGV;
extern char D_L01_0025D3C0[];
extern HelpLine D_L01_0029FF98;

extern void PAUSEMENU_Render__FP10tPAUSEMENU(void *menu);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int id, unsigned char layer, int a, int b,
                                            float sx, float sy, float angle, unsigned int color, float extra);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, HUD_BoundingBox16 *box, float scale);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, char *text);
extern void ModifyMarginsByOffset__17HUD_BoundingBox16ss(HUD_BoundingBox16 *box, short dx, short dy);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_DrawRectangleArea__FssssffUiUiUiUif(short x0, short y0, short x1, short y1, float sx, float sy,
                                                    unsigned int c0, unsigned int c1, unsigned int c2,
                                                    unsigned int c3, float angle);
extern void HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(HUD_BoundingBox16 *box, unsigned int a, unsigned int b,
                                                     float x, float y);
extern void HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(const unsigned int *line, HUD_BoundingBox16 *box,
                                                               float *out);

static __inline__ void DrawSprite(unsigned int id, float scale, float angle)
{
    HUD_DrawWidget3d__FUiUciifffUif(id, 0, 0, 0, scale, scale, angle, 0xFFFFFFFF, 0.0f);
}

void SCRNAUDIOVIS_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    HelpLine help;
    short center, bottom, width;
    char *text;

    PAUSEMENU_Render__FP10tPAUSEMENU(D_L01_0025D3C0);
    DrawSprite(0x290, 1.0f, 0.0f);
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x90, &box, 0.0f);
    center = GetCenterX__17HUD_BoundingBox16(&box);
    bottom = box.y1;
    text = GetStr__Fi(0x6E0);
    HUD_FontPrintCenter__FssPCc(center, bottom, text);

    DrawSprite(0x289, 1.0f, 0.0f);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x89, &box, 0.0f);
    ModifyMarginsByOffset__17HUD_BoundingBox16ss(&box, 1, 1);
    width = (short)(int)(GetWidth__17HUD_BoundingBox16(&box) * (pGV->value20 / 255.0f));
    box.x1 = box.x0 + width + 1;
    box.x0 = box.x0 + 1;
    HUD_DrawRectangleArea__FssssffUiUiUiUif(box.x0, box.y0, box.x1, box.y1, 1.0f, 1.0f,
                                            0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);

    help = D_L01_0029FF98;
    HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(&box, 0x94, 0x93, 0.0f, 0.0f);
    HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(help.v, &box, 0);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x8F, &box, 0.0f);
    ModifyMarginsByOffset__17HUD_BoundingBox16ss(&box, 1, 1);
    width = (short)(int)(GetWidth__17HUD_BoundingBox16(&box) * (pGV->value1C / 255.0f));
    box.x1 = box.x0 + width + 1;
    box.x0 = box.x0 + 1;
    HUD_DrawRectangleArea__FssssffUiUiUiUif(box.x0, box.y0, box.x1, box.y1, 1.0f, 1.0f,
                                            0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
}
