/* HoloMonocle_InitHUDTextBoxes__Fv -- 932 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lays out the five text windows of the holo-monocle display: each one is
 * centred in the bounding box of its HUD widget, with a small margin.
 * The European release makes the margins smaller.
 */

typedef struct HUD_BoundingBox16 {
    int left;   /* 0x00 */
    int top;    /* 0x04 */
    int right;  /* 0x08 */
    int bottom; /* 0x0C */
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    int left;                 /* 0x00 */
    int top;                  /* 0x04 */
    int right;                /* 0x08 */
    int height;               /* 0x0C */
    short marginX;            /* 0x10 */
    short marginY;            /* 0x12 */
    char pad_14[0x0C];
    unsigned int flags;       /* 0x20 */
    char pad_24[0x15];
    unsigned char autoScroll; /* 0x39 */
    char pad_3A[0x1E];
} tFontPrintWindowData;

#define TEXT_COLOR 0x40602020

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);

extern tFontPrintWindowData D_L01_003B1D60;
extern tFontPrintWindowData D_L01_003B1DB8;
extern tFontPrintWindowData D_L01_003B1E10;
extern tFontPrintWindowData D_L01_003B1E68;
extern tFontPrintWindowData D_L01_003B1EC0;

void HoloMonocle_InitHUDTextBoxes__Fv(void)
{
    HUD_BoundingBox16 box;
    int x;
    int y;
    int width;
    int height;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x36, &box, 0.0f);
    x = GetCenterX__17HUD_BoundingBox16(&box);
    width = GetWidth__17HUD_BoundingBox16(&box);
    y = GetCenterY__17HUD_BoundingBox16(&box) + 5;
    height = GetHeight__17HUD_BoundingBox16(&box) - 10;
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003B1D60, x, y, width, height, TEXT_COLOR);
    D_L01_003B1D60.top += 2;
    D_L01_003B1D60.height -= 2;
    D_L01_003B1D60.marginX = 2;
    D_L01_003B1D60.marginY = 0;
    D_L01_003B1D60.flags |= 0x840;
    D_L01_003B1D60.autoScroll = 0;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x37, &box, 0.0f);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
        &D_L01_003B1DB8, GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box) + 5,
        GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box) - 10, TEXT_COLOR);
    D_L01_003B1DB8.top += 2;
    D_L01_003B1DB8.height -= 2;
    D_L01_003B1DB8.marginX = 2;
    D_L01_003B1DB8.marginY = 0;
    D_L01_003B1DB8.flags |= 0x840;
    D_L01_003B1DB8.autoScroll = 0;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x39, &box, 0.0f);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
        &D_L01_003B1E10, GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box) + 5,
        GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box) - 10, TEXT_COLOR);
    D_L01_003B1E10.top += 2;
    D_L01_003B1E10.height -= 2;
    D_L01_003B1E10.marginX = 2;
    D_L01_003B1E10.marginY = 0;
    D_L01_003B1E10.flags |= 0x40;
    D_L01_003B1E10.autoScroll = 0;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x3B, &box, 0.0f);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
        &D_L01_003B1E68, GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box) + 5,
        GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box) - 10, TEXT_COLOR);
    D_L01_003B1E68.top += 2;
    D_L01_003B1E68.height -= 2;
    D_L01_003B1E68.marginX = 2;
    D_L01_003B1E68.marginY = 0;
    D_L01_003B1E68.flags |= 0x40;
    D_L01_003B1E68.autoScroll = 0;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x35, &box, 0.0f);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
        &D_L01_003B1EC0, GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box) + 5,
        GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box) - 10, TEXT_COLOR);
    D_L01_003B1EC0.top += 2;
    D_L01_003B1EC0.height -= 2;
    D_L01_003B1EC0.marginX = 2;
    D_L01_003B1EC0.marginY = 0;
    D_L01_003B1EC0.flags |= 0x40;
    D_L01_003B1EC0.autoScroll = 0;
}
