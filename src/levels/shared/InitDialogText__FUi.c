/* InitDialogText__FUi -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the dialog font colour, sizes the dialog print window from a HUD bounding
 * box, then stores the localised string for the given key in the window.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C42A8.c, with the
 * window sizing taken from rac-sac-decomp src/levels/shared/SCRNHELPLOG_Init__Fv.c.
 */

typedef struct {
    char pad_00[0x14];
    char *text_14;
    char pad_18[0x8];
    int field_20;
    char pad_24[0x15];
    unsigned char b39;
} DialogWindow;

extern DialogWindow D_L01_003A6558;

extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, void *box, float f);
extern int GetCenterX__17HUD_BoundingBox16(void *box);
extern int GetCenterY__17HUD_BoundingBox16(void *box);
extern int GetWidth__17HUD_BoundingBox16(void *box);
extern int GetHeight__17HUD_BoundingBox16(void *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
    DialogWindow *win, short x, short y, short w, short h, unsigned int color);
extern char *GetStr__Fi(int id);

void InitDialogText__FUi(int id)
{
    char box[16];
    short x;
    short y;
    short w;
    short h;
    DialogWindow *win;

    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xEA, box, 0.0f);
    win = &D_L01_003A6558;
    x = (short)GetCenterX__17HUD_BoundingBox16(box);
    y = (short)GetCenterY__17HUD_BoundingBox16(box);
    w = (short)GetWidth__17HUD_BoundingBox16(box);
    h = (short)GetHeight__17HUD_BoundingBox16(box);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(win, x, y, w, h, 0x40602020);
    win->field_20 = 0x801;
    win->b39 = 0;
    win->text_14 = GetStr__Fi(id);
}
