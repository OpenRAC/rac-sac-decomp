/* MCP_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the 0x54-byte font print window record, then fills in its rectangle
 * around the given centre and size, the flags, a mode word, padding, a
 * default colour and a count of 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/MCP_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi.c (commit 3470a58cb).
 */

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    short padX;
    short padY;
    unsigned char pad14[0xC];
    int field20;
    unsigned char field24;
    unsigned char pad25[3];
    unsigned int flags;
    unsigned int color;
    int field30;
    unsigned char pad34[0x18];
    int field4C;
    unsigned char pad50[4];
} tFontPrintWindowData;

extern void *memset(void *destination, int value, unsigned int size);

void MCP_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int flags) {
    memset(window, 0, 0x54);
    window->left = x - (width >> 1);
    window->right = x + (width >> 1);
    window->top = y - (height >> 1);
    window->bottom = y + (height >> 1);
    window->flags = flags;
    window->field20 = 0x85;
    window->field24 = 0;
    window->padX = 8;
    window->padY = 8;
    window->field30 = 1;
    window->color = 0xFFC0C0C0;
    window->field4C = 0;
}
