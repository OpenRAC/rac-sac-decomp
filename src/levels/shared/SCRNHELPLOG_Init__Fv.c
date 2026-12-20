/* SCRNHELPLOG_Init__Fv -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the help-log print window from the HUD bounding box and
 * allocates the help-log map buffer.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C42A8.c.
 */

typedef struct {
    char pad_00[0x20];
    int flags_20;
    char pad_24[0x15];
    unsigned char b39_39;
} HelpLogWindow;

extern HelpLogWindow D_L01_003A6938;
extern void *D_L01_00262928;

extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, void *box, float f);
extern int GetCenterX__17HUD_BoundingBox16(void *box);
extern int GetCenterY__17HUD_BoundingBox16(void *box);
extern int GetWidth__17HUD_BoundingBox16(void *box);
extern int GetHeight__17HUD_BoundingBox16(void *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
    HelpLogWindow *win, short x, short y, short w, short h, unsigned int color);
extern void *GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(int slot);
extern void func_L01_09D018(void);

void SCRNHELPLOG_Init__Fv(void)
{
    char box[16];
    short x;
    short y;
    short w;
    short h;
    HelpLogWindow *win;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xF8, box, 0.0f);
    win = &D_L01_003A6938;
    x = (short)GetCenterX__17HUD_BoundingBox16(box);
    y = (short)GetCenterY__17HUD_BoundingBox16(box);
    w = (short)GetWidth__17HUD_BoundingBox16(box);
    h = (short)GetHeight__17HUD_BoundingBox16(box);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(win, x, y, w, h, 0x40602020);
    win->flags_20 |= 0x840;
    win->b39_39 = 0;
    D_L01_00262928 = GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(0);
    func_L01_09D018();
}
