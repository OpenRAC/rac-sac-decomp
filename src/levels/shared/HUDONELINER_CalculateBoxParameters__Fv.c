/* HUDONELINER_CalculateBoxParameters__Fv -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the one-line message box that fits the text and sets up the scrolling
 * print window inside it.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int height;                     /* 0x0C */
    short unk_10;                   /* 0x10 */
    short unk_12;                   /* 0x12 */
    const char *text;               /* 0x14 */
    char pad_18[8];
    unsigned int flags;             /* 0x20 */
} tFontPrintWindowData;

extern char D_L01_003A2FD8[];
extern int D_L01_0025CD58;
extern int D_L01_0025CE74;
extern int D_L01_0025CE78;
extern int D_L01_0025CE7C;
extern HUD_BoundingBox16 D_L01_003A3130;
extern tFontPrintWindowData D_L01_003A30D8;

extern int HUD_FontStringPixelLength__FPCc(const char *text);
extern int HUDONELINER_CalculateWindowSize__FUi(unsigned int width);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x,
                                                                                 short y, short width, short height,
                                                                                 unsigned int color);
extern void HUD_FontPrintWindowSetYScroll__FP20tFontPrintWindowDatai(tFontPrintWindowData *window, int scroll);

void HUDONELINER_CalculateBoxParameters__Fv(void)
{
    short x;
    short y;
    short width;
    short height;
    unsigned int half;

    D_L01_0025CD58 = HUD_FontStringPixelLength__FPCc(D_L01_003A2FD8);
    switch (HUDONELINER_CalculateWindowSize__FUi(D_L01_0025CD58 + 8)) {
    case 1:
        D_L01_0025CE74 = 0x37D;
        D_L01_0025CE78 = 0x37F;
        D_L01_0025CE7C = 0x5F;
        D_L01_0025CD58 = 0xF8;
        break;
    case 0:
    default:
        D_L01_0025CE74 = 0x37C;
        D_L01_0025CE78 = 0x37E;
        D_L01_0025CE7C = 0x5E;
        break;
    }

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_L01_0025CE7C, &D_L01_003A3130, 0.0f);
    x = GetCenterX__17HUD_BoundingBox16(&D_L01_003A3130);
    y = GetCenterY__17HUD_BoundingBox16(&D_L01_003A3130);
    width = GetWidth__17HUD_BoundingBox16(&D_L01_003A3130);
    height = GetHeight__17HUD_BoundingBox16(&D_L01_003A3130);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003A30D8, x, y, width, height,
                                                                         0x60402020);
    D_L01_003A30D8.unk_10 = 4;
    D_L01_003A30D8.unk_12 = 4;
    D_L01_003A30D8.text = D_L01_003A2FD8;
    D_L01_003A30D8.flags |= 3;
    half = (unsigned int)(D_L01_0025CD58 + 1) >> 1;
    D_L01_003A30D8.left = 0xEC - half;
    D_L01_003A30D8.right = half + 0xF4;
    if (D_L01_0025CD58 & 1) {
        D_L01_003A30D8.right = half + 0xF5;
    }
    HUD_FontPrintWindowSetYScroll__FP20tFontPrintWindowDatai(&D_L01_003A30D8, -D_L01_003A3130.bottom);
}
