/* HUD_PromptRender__Fv -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the active prompt: a box fitted to its wrapped text, the text and the brackets.
 */

typedef struct HUD_BoundingBox16 {
    int left;                   /* 0x0 */
    int top;                    /* 0x4 */
    int right;                  /* 0x8 */
    int bottom;                 /* 0xC */
} HUD_BoundingBox16;

typedef struct PrintWrapDesc {
    int unk_00;                 /* 0x0 */
    unsigned int width;         /* 0x4 */
    int unk_08;                 /* 0x8 */
    unsigned int lines;         /* 0xC */
} PrintWrapDesc;

extern int D_L01_0025CBF0;
extern char *D_L01_0025CC08;
extern int D_L01_0025CC04;
extern PrintWrapDesc D_L01_003A2FB8;
extern void HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(PrintWrapDesc *desc, unsigned short width, char *text);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
struct DrawObj;
extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(const PrintWrapDesc *desc, short x, short y, const char *text);
extern void HUD_PromptDrawBrackets__FR17HUD_BoundingBox16Us(HUD_BoundingBox16 *box, unsigned short lines);

void HUD_PromptRender__Fv(void)
{
    HUD_BoundingBox16 box;
    int x;
    int y;
    unsigned int width;
    unsigned int height;

    if (D_L01_0025CBF0) {
        HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(&D_L01_003A2FB8, 380, D_L01_0025CC08);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(100, &box, 0.0f);
        box.bottom += D_L01_0025CC04;
        box.top += D_L01_0025CC04;
        x = GetCenterX__17HUD_BoundingBox16(&box);
        y = GetCenterY__17HUD_BoundingBox16(&box);
        height = D_L01_003A2FB8.lines * 16;
        width = D_L01_003A2FB8.width;
        box.left = x - width / 2 - 4;
        box.right = x + width / 2 + 4;
        box.top = y - height / 2;
        box.bottom = y + height / 2;
        HUD_DrawRectangleSimpleArea__FssssUi(box.left, box.top, box.right, box.bottom, 0x80404040);
        HUD_FontSetColor__FUi(0xFFFFFFFF);
        HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(&D_L01_003A2FB8, GetCenterX__17HUD_BoundingBox16(&box),
                                                   GetCenterY__17HUD_BoundingBox16(&box), D_L01_0025CC08);
        HUD_PromptDrawBrackets__FR17HUD_BoundingBox16Us(&box, D_L01_003A2FB8.lines);
    }
}
