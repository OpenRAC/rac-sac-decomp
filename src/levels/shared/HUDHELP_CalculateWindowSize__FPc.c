/* HUDHELP_CalculateWindowSize__FPc -- 676 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lays the help text out in ever larger windows until it fits, and returns the
 * index of the window size chosen.
 */

typedef struct HUD_BoundingBox16 {
    int left, top, right, bottom;
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    HUD_BoundingBox16 rect; /* 0x00 */
    int unk_10;
    const char *text;       /* 0x14 */
    char pad_18[8];
    unsigned int flags;     /* 0x20 */
    char unk_24;
    unsigned char lineCount; /* 0x25 */
    char pad_26[0x32];
} tFontPrintWindowData;

extern tFontPrintWindowData D_L01_003A2EA8;
extern HUD_BoundingBox16 D_L01_003A2F20;
extern const char *D_L01_0025CB88;
extern unsigned int D_L01_0025CB9C; /* width of a one-line message */
extern unsigned int D_L01_0025CBA0; /* window height */

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern int HUD_FontStringPixelLength__FPCc(const char *text);

int HUDHELP_CalculateWindowSize__FPc(char *text)
{
    int size = 2;
    short x, y, width, height;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x4C, &D_L01_003A2F20, 0.0f);
    x = GetCenterX__17HUD_BoundingBox16(&D_L01_003A2F20);
    y = GetCenterY__17HUD_BoundingBox16(&D_L01_003A2F20);
    width = GetWidth__17HUD_BoundingBox16(&D_L01_003A2F20);
    height = GetHeight__17HUD_BoundingBox16(&D_L01_003A2F20);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003A2EA8, x, y, width, height, 0x60402020);
    D_L01_003A2EA8.text = D_L01_0025CB88;
    D_L01_003A2EA8.flags |= 0x60;
    HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003A2EA8);
    if (D_L01_003A2EA8.lineCount < 2) {
        size = 0;
        D_L01_003A2EA8.flags |= 3;
        D_L01_0025CB9C = HUD_FontStringPixelLength__FPCc(text);
    } else if (D_L01_003A2EA8.lineCount < 3) {
        size = 0;
    } else {
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x4D, &D_L01_003A2F20, 0.0f);
        D_L01_003A2EA8.rect = D_L01_003A2F20;
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003A2EA8);
        if (D_L01_003A2EA8.lineCount < 4) {
            size = 1;
        } else if (D_L01_003A2EA8.lineCount < 5) {
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x4E, &D_L01_003A2F20, 0.0f);
            D_L01_003A2EA8.rect = D_L01_003A2F20;
        } else if (D_L01_003A2EA8.lineCount < 6) {
            size = 3;
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x4F, &D_L01_003A2F20, 0.0f);
            D_L01_003A2EA8.rect = D_L01_003A2F20;
        } else {
            size = 4;
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x50, &D_L01_003A2F20, 0.0f);
            D_L01_003A2EA8.rect = D_L01_003A2F20;
        }
    }
    D_L01_0025CBA0 = GetHeight__17HUD_BoundingBox16(&D_L01_003A2F20);
    D_L01_003A2EA8.flags &= ~0x60;
    return size;
}
