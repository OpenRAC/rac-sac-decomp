/* HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the font print window record, fills in the rectangle from a centre,
 * size, a 0x85 mode word, 8-pixel padding, a default colour and a count of 1,
 * then runs the auto-scroll initialiser and sets the remaining defaults.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0AB3E0.c.
 */

typedef struct tFontPrintWindowData {
    int x0, y0, x1, y1;
    short w10, w12;
    int i14, i18, i1C, i20;
    char b24;
    char pad25[3];
    int i28, i2C, i30;
    char pad34[5];
    char b39;
    char pad3A[10];
    int i44;
    char pad48;
    char b49;
    char pad4A[2];
    int i4C;
    char pad50[2];
    char b52;
    char pad53;
} tFontPrintWindowData;

extern void *memset(void *p, int c, unsigned n);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(tFontPrintWindowData *w);

void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *w, short x, short y, short hw, short hh, unsigned int val)
{
    memset(w, 0, 0x54);
    w->x0 = x - (hw >> 1);
    w->x1 = x + (hw >> 1);
    w->y0 = y - (hh >> 1);
    w->y1 = y + (hh >> 1);
    w->i28 = val;
    w->i20 = 0x85;
    w->b24 = 0;
    w->w10 = 8;
    w->w12 = 8;
    w->i30 = 1;
    w->i2C = 0xFFC0C0C0;
    w->i4C = 0;
    w->b39 = 1;
    HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(w);
    w->i44 = 4;
    w->i18 = 0;
    w->b49 = 0;
    w->b52 = 0;
}
