/* SCRNCAMCTR_Render__Fv -- 364 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the camera control screen: background, title, help line and menu.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct tPAUSEMENU {
    char pad_00[0x1C];
    int cursorColor;                /* 0x1C */
} tPAUSEMENU;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

typedef struct HelpLine {
    unsigned int text[4];           /* 0x00 */
} HelpLine;

extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx[];
extern tPAUSEMENU D_L01_0025DA00;
extern const HelpLine D_L01_0029FF98;

extern int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX,
                                           float scaleY, float angle, unsigned int color, float time);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern int HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(HUD_BoundingBox16 *box, unsigned int first, unsigned int second,
                                                   float firstTime, float secondTime);
extern int HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(const unsigned int *text, HUD_BoundingBox16 *box,
                                                             float *width);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(tPAUSEMENU *menu);

/* Draws a widget at its own place and size. */
static __inline__ void DrawWidget(unsigned int widget)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void SCRNCAMCTR_Render__Fv(void)
{
    HUD_BoundingBox16 box;

    D_L01_0025DA00.cursorColor = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFx);
    DrawWidget(0x2AB);
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x9C, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x6DF));
    DrawWidget(0x2AA);
    {
        HelpLine help = D_L01_0029FF98;

        HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(&box, 0xA4, 0xA3, 0.0f, 0.0f);
        box.left = 10;
        box.right = 470;
        HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(help.text, &box, 0);
    }
    PAUSEMENU_Render__FP10tPAUSEMENU(&D_L01_0025DA00);
}
