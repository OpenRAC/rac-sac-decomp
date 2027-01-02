/* SCRNSPECIALMENU_Render__Fv -- 252 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the special-features menu; while its fifth entry is selected, also
 * prints that entry's description inside the text widget of the screen.
 */

typedef struct tPAUSEMENU {
    void **nodes;                           /* 0x00 */
    unsigned int numItems;                  /* 0x04 */
    int current;                            /* 0x08 */
    char pad_0C[0x98];
} tPAUSEMENU;

typedef struct HUD_BoundingBox16 {
    short v[8];                             /* 0x00 */
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    int left;                               /* 0x00 */
    int top;                                /* 0x04 */
    char pad_08[0x58];
} tFontPrintWindowData;

extern tPAUSEMENU D_L01_00263D40;
extern void PAUSEMENU_Render__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintWindowAreaSetText__FP20tFontPrintWindowDataPc(tFontPrintWindowData *window, char *text);
extern void HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(tFontPrintWindowData *window, float scaleX, float scaleY);

void SCRNSPECIALMENU_Render__Fv(void)
{
    PAUSEMENU_Render__FP10tPAUSEMENU(&D_L01_00263D40);
    if (D_L01_00263D40.current == 4) {
        HUD_BoundingBox16 box;
        tFontPrintWindowData window;

        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1E7, &box, 0.0f);
        HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&window,
            GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
            GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box), 0xE0301010);
        window.top -= 4;
        HUD_FontPrintWindowAreaSetText__FP20tFontPrintWindowDataPc(&window, GetStr__Fi(0xB69));
        HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&window, 0.85f, 0.85f);
    }
}
