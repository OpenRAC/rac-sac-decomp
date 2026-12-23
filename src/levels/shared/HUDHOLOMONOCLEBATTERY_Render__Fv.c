/* HUDHOLOMONOCLEBATTERY_Render__Fv -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the holo-monocle battery: its frame, the bar with the used-up part
 * blacked out from the top, and optionally the charge as a percentage.
 */

typedef struct HUD_BoundingBox16 {
    int left;    /* 0x00 */
    int top;     /* 0x04 */
    int right;   /* 0x08 */
    int bottom;  /* 0x0C */
} HUD_BoundingBox16;

extern int D_L01_0026A608;           /* visible */
extern float D_L01_0026A60C;         /* progress, 0..1 */
extern unsigned int D_L01_0026A614;  /* bar colour, bottom */
extern unsigned int D_L01_0026A618;  /* bar colour, top */
extern int D_L01_0026A61C;           /* caption shown */

extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern void HUD_DrawRectangleArea__FssssffUiUiUiUif(short left, short top, short right, short bottom,
                                                    float sx, float sy, unsigned int c0, unsigned int c1,
                                                    unsigned int c2, unsigned int c3, float z);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *self);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern int sprintf(char *out, const char *format, ...);

void HUDHOLOMONOCLEBATTERY_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    char text[16];
    int bottom;

    if (D_L01_0026A608 != 0) {
        HUD_DrawScreen__FUiUif(12, 0xFFFFFFFF, 0.0f);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x33, &box, 0.0f);
        HUD_DrawRectangleArea__FssssffUiUiUiUif(box.left, box.top, box.right, box.bottom, 1.0f, 1.0f,
                                                D_L01_0026A618, D_L01_0026A618, D_L01_0026A614, D_L01_0026A614,
                                                0.0f);
        bottom = box.top + (1.0f - D_L01_0026A60C) * (box.bottom - box.top);
        HUD_DrawRectangleArea__FssssffUiUiUiUif(box.left, box.top, box.right, bottom, 1.0f, 1.0f, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0.0f);
        if (D_L01_0026A61C != 0) {
            sprintf(text, "%%%i", (unsigned int)(D_L01_0026A60C * 100.0f));
            HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom + 15, text);
        }
    }
}
