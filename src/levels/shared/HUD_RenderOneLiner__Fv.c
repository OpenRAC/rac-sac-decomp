/* HUD_RenderOneLiner__Fv -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the one-line message window with a cap at each end, and plays its
 * sound the first time it shows.
 */

typedef struct HUD_BoundingBox16 {
    int left, top, right, bottom;
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    HUD_BoundingBox16 box;          /* 0x00 */
    char pad_10[0x30];
} tFontPrintWindowData;

extern unsigned char D_L01_0025CD10;    /* the message blinks */
extern int D_L01_0025CD0C;              /* updates left */
extern tFontPrintWindowData D_L01_003A30D8;
extern unsigned int D_L01_0025CE74;     /* left cap */
extern unsigned int D_L01_0025CE78;     /* right cap */
extern unsigned char D_L01_0025CE80;    /* sound wanted */
extern unsigned char D_L01_0025CE81;    /* sound played */

extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

static __inline__ void DrawCap(unsigned int widget, int x, int y)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void HUD_RenderOneLiner__Fv(void)
{
    int y;

    if ((!D_L01_0025CD10 && D_L01_0025CD0C != 0) || (D_L01_0025CD10 && (D_L01_0025CD0C & 8))) {
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003A30D8);
    }
    if (D_L01_0025CD0C != 0) {
        y = GetCenterY__17HUD_BoundingBox16(&D_L01_003A30D8.box);
        DrawCap(D_L01_0025CE74, D_L01_003A30D8.box.left + 1, y);
        y = GetCenterY__17HUD_BoundingBox16(&D_L01_003A30D8.box);
        DrawCap(D_L01_0025CE78, D_L01_003A30D8.box.right - 1, y);
        if (D_L01_0025CE80) {
            D_L01_0025CE81 = 1;
            D_L01_0025CE80 = 0;
            HUDSOUND_Play__F9eHUDSOUND(10);
        }
    }
}
