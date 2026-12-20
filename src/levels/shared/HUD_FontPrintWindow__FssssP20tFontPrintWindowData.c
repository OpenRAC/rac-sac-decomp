/* HUD_FontPrintWindow__FssssP20tFontPrintWindowData -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the window's bounds from a centre point and a half-size pair, then
 * prints the window's area.
 */

typedef struct tFontPrintWindowData {
    int left;            /* 0x00 */
    int top;             /* 0x04 */
    int right;           /* 0x08 */
    int bottom;          /* 0x0C */
} tFontPrintWindowData;

extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *win);

void HUD_FontPrintWindow__FssssP20tFontPrintWindowData(short x, short y, short w, short h, tFontPrintWindowData *win)
{
    int halfW = w >> 1;
    int halfH = h >> 1;

    win->left = x - halfW;
    win->right = x + halfW;
    win->top = y - halfH;
    win->bottom = y + halfH;
    HUD_FontPrintWindowArea__FP20tFontPrintWindowData(win);
}
