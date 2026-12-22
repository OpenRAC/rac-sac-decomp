/* HUDPROMQ_ResetAndInit__Fii -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the queue of prompts and moves the prompt window so that it is centred on a
 * point of the screen; its widgets start hidden.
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

typedef struct PromptWidget {
    unsigned int id;                /* 0x00 */
    char pad_04[0x14];
} PromptWidget;

typedef struct PromptLayout {
    int textWidget;                 /* 0x00 */
    unsigned int frameWidget;       /* 0x04 */
    PromptWidget widgets[4];        /* 0x08 */
} PromptLayout;

extern PromptLayout D_FE_000FC850;
extern tFontPrintWindowData D_FE_001BEAE0;
extern int D_FE_000FC824;
extern int D_FE_000FC828;
extern int D_FE_000FC83C;
extern int D_FE_000FC840;
extern int D_FE_000FC84C;
extern void HUDPROMQ_Terminate__Fb(int hideNow);

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget,
                                                        HUD_BoundingBox16 *box, float time);

extern int GetCenterX__17HUD_BoundingBox16(const HUD_BoundingBox16 *self);
extern int GetCenterY__17HUD_BoundingBox16(const HUD_BoundingBox16 *self);
extern int GetWidth__17HUD_BoundingBox16(const HUD_BoundingBox16 *self);
extern int GetHeight__17HUD_BoundingBox16(const HUD_BoundingBox16 *self);

extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
    tFontPrintWindowData *window, short x, short y, short width, short height,
    unsigned int color);

extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);

void HUDPROMQ_ResetAndInit__Fii(int centerX, int centerY)
{
    HUD_BoundingBox16 box;
    short x;
    short y;
    short width;
    short height;
    unsigned int i;

    HUDPROMQ_Terminate__Fb(0);
    D_FE_000FC83C = 0;
    D_FE_000FC840 = 0;
    D_FE_000FC84C = 0;
    D_FE_001BEAE0.text = 0;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_FE_000FC850.frameWidget, &box, 0.0f);
    D_FE_000FC824 = centerX - GetCenterX__17HUD_BoundingBox16(&box);
    D_FE_000FC828 = centerY - GetCenterY__17HUD_BoundingBox16(&box);
    box.left += D_FE_000FC824;
    box.right += D_FE_000FC824;
    box.top += D_FE_000FC828;
    box.bottom += D_FE_000FC828;

    x = GetCenterX__17HUD_BoundingBox16(&box);
    y = GetCenterY__17HUD_BoundingBox16(&box);
    width = GetWidth__17HUD_BoundingBox16(&box);
    height = GetHeight__17HUD_BoundingBox16(&box);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_FE_001BEAE0, x, y, width,
                                                                         height, 0x40602020);
    D_FE_001BEAE0.text = 0;
    for (i = 0; i < 4; i++)
        HUD_SetWidgetVisibility__FUib(D_FE_000FC850.widgets[i].id, 0);
}
