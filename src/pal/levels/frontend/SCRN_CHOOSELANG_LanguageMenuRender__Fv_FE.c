/* SCRN_CHOOSELANG_LanguageMenuRender__Fv -- 652 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the language choice screen, which only the European release has: the title, the
 * explanation, the prompt at the bottom and the name of the selected language, then the
 * flags, four columns by three rows; the selected flag pulses.
 */

#define COLUMNS 4
#define ROWS 3
#define FIRST_FLAG_WIDGET 0x1EE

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
    int bottom;                     /* 0x0C */
    char pad_10[4];
    const char *text;               /* 0x14 */
    char pad_18[0x48];
} tFontPrintWindowData;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;
typedef struct AglTexture AglTexture;

extern tHUDCYCLEFX D_PAL_FE_000FC058;
extern int D_PAL_FE_000FC080;    /* selected column */
extern int D_PAL_FE_000FC084;    /* selected row */

extern void HUD_FontSetColor__FUi(unsigned int color);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern const char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern void HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(tFontPrintWindowData *window, float scaleX, float scaleY);
extern unsigned int func_PAL_FE_0388F0(int column, int row);
extern int func_PAL_FE_038920(int column, int row);
extern unsigned int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *cycle);
extern AglTexture *GetLangFlagTextureID__14DrawObjManagerUi(unsigned int flag);
extern void HUD_DrawTextureSimpleArea__FP10AglTextureP17HUD_BoundingBox16Ui(AglTexture *texture, HUD_BoundingBox16 *box, unsigned int color);

void SCRN_CHOOSELANG_LanguageMenuRender__Fv(void)
{
    HUD_BoundingBox16 box;
    tFontPrintWindowData window;
    unsigned int row;
    unsigned int column;

    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1FD, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x751));

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1FB, &box, 0.0f);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&window,
        GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
        GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box), 0x40602020);
    window.text = GetStr__Fi(0x752);
    HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&window, 0.9f, 0.9f);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1FE, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x727));

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1FA, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom,
        GetStr__Fi(func_PAL_FE_038920(D_PAL_FE_000FC080, D_PAL_FE_000FC084)));

    for (row = 0; row < ROWS; row++) {
        for (column = 0; column < COLUMNS; column++) {
            unsigned int flag = func_PAL_FE_0388F0(column, row);

            if (flag != 0) {
                unsigned int color = 0xFFFFFFFF;

                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(FIRST_FLAG_WIDGET + row + column * ROWS, &box, 0.0f);
                if (column == D_PAL_FE_000FC080 && row == D_PAL_FE_000FC084) {
                    color = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(&D_PAL_FE_000FC058);
                }
                HUD_DrawTextureSimpleArea__FP10AglTextureP17HUD_BoundingBox16Ui(
                    GetLangFlagTextureID__14DrawObjManagerUi(flag), &box, color);
            }
        }
    }
}
