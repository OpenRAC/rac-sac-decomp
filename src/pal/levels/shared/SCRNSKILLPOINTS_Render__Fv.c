/* SCRNSKILLPOINTS_Render__Fv -- 588 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the skill point screen: titles, menu, number of points earned and the
 * description, reward and picture of the selected skill point.
 */

typedef struct { int left, top, right, bottom; } HUD_BoundingBox16;

typedef struct {
    char pad_00[0x14];
    const char *text;     /* 0x14 */
    char pad_18[0x28];
} tFontPrintWindowData;

typedef struct {
    char pad_00[0xD4];
    int description;      /* 0xD4 */
    int title;            /* 0xD8 */
    int hasPicture;       /* 0xDC */
} MenuItem;

typedef struct { char pad_00[0xA8]; } tPAUSEMENU;

extern unsigned char SCRNSKILLPOINTS_vars;
extern const char D_L01_0029FB68[];
extern MenuItem *D_L01_00265468;
extern tPAUSEMENU D_L01_003A9750;
extern tFontPrintWindowData D_L01_003A97F8;

extern int sprintf(char *out, const char *format, ...);
extern char *GetStr__Fi(int id);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintRight__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern MenuItem *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern int BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(unsigned int slot, HUD_BoundingBox16 *box, unsigned int color);

void SCRNSKILLPOINTS_Render__Fv(void)
{
    char text[16];
    HUD_BoundingBox16 box;
    MenuItem *item;

    HUD_DrawScreen__FUiUif(0x2C, 0xFFFFFFFF, 0.0f);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1D6, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x771));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1D8, &box, 0.0f);
    HUD_FontPrintRight__FssPCc(box.right, box.bottom, GetStr__Fi(0x6C9));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1D1, &box, 0.0f);
    HUD_FontPrintLeft__FssPCc(box.left, box.bottom, GetStr__Fi(0x76D));

    HUD_SetUseEncodedTextColorTo__Fb(0);
    PAUSEMENU_Render__FP10tPAUSEMENU(&D_L01_003A9750);
    HUD_SetUseEncodedTextColorTo__Fb(1);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1D5, &box, 0.0f);
    sprintf(text, D_L01_0029FB68, SCRNSKILLPOINTS_vars, 0x41);
    HUD_FontPrintLeft__FssPCc(box.left, box.bottom, text);

    item = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A9750);
    if (item) {
        int plainText;

        D_L01_003A97F8.text = GetStr__Fi(item->description);
        if (D_L01_00265468 != item) {
            HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003A97F8);
            D_L01_00265468 = item;
        }
        HUD_FontSetColor__FUi(0xFFFFFFFF);
        plainText = 0;
        if (item->description == 0x1032 || item->description == 0x1035)
            plainText = 1;
        if (plainText)
            HUD_SetUseEncodedTextColorTo__Fb(0);
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003A97F8);
        if (plainText)
            HUD_SetUseEncodedTextColorTo__Fb(1);

        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1D3, &box, 0.0f);
        HUD_FontPrintRight__FssPCc(box.right, box.bottom, GetStr__Fi(item->title));
        if (item->hasPicture) {
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1D7, &box, 0.0f);
            BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(0, &box, 0xFFFFFFFF);
        }
    }
}
