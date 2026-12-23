/* HUDDIAG_ResetAndInit__Fii -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the dialog and moves its window so that it is centred on a point of the
 * screen. The last loop does not use its counter: it hides the button widget of the
 * current style six times.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    char pad_00[0x14];
    int text;                       /* 0x14 */
} tFontPrintWindowData;

typedef struct DialogStyle {
    unsigned int textWidget;        /* 0x00 */
    unsigned int frameWidget;       /* 0x04 */
    unsigned int buttonWidget;      /* 0x08 */
    unsigned int unk_0C[3];         /* 0x0C */
} DialogStyle;

extern DialogStyle D_FE_000FB740[6];
extern tFontPrintWindowData D_FE_001B2A20;
extern char D_FE_001B2A00[0x20];
extern int D_FE_000FB710;
extern int D_FE_000FB714;
extern int D_FE_000FB71C;
extern int D_FE_000FB72C;
extern int D_FE_000FB73C;
extern void HUDDIAG_Terminate__Fb(int silent);
extern void *memset(void *dst, int value, unsigned int size);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(const HUD_BoundingBox16 *self);
extern int GetCenterY__17HUD_BoundingBox16(const HUD_BoundingBox16 *self);
extern int GetWidth__17HUD_BoundingBox16(const HUD_BoundingBox16 *self);
extern int GetHeight__17HUD_BoundingBox16(const HUD_BoundingBox16 *self);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
    tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);

void HUDDIAG_ResetAndInit__Fii(int centerX, int centerY)
{
    HUD_BoundingBox16 box;
    short x;
    short y;
    short width;
    short height;
    unsigned int i;

    HUDDIAG_Terminate__Fb(0);
    D_FE_000FB71C = 1;
    memset(D_FE_001B2A00, 0, sizeof(D_FE_001B2A00));
    D_FE_000FB72C = 0;
    D_FE_001B2A20.text = 0;
    D_FE_000FB73C = 0;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_FE_000FB740[0].frameWidget, &box, 0.0f);
    D_FE_000FB710 = centerX - GetCenterX__17HUD_BoundingBox16(&box);
    D_FE_000FB714 = centerY - GetCenterY__17HUD_BoundingBox16(&box);
    box.left += D_FE_000FB710;
    box.right += D_FE_000FB710;
    box.top += D_FE_000FB714;
    box.bottom += D_FE_000FB714;

    x = GetCenterX__17HUD_BoundingBox16(&box);
    y = GetCenterY__17HUD_BoundingBox16(&box);
    width = GetWidth__17HUD_BoundingBox16(&box);
    height = GetHeight__17HUD_BoundingBox16(&box);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_FE_001B2A20, x, y, width,
                                                                         height, 0x40602020);
    D_FE_001B2A20.text = 0;
    for (i = 0; i < 6; i++) {
        HUD_SetWidgetVisibility__FUib(D_FE_000FB740[D_FE_000FB73C].buttonWidget, 0);
    }
}
