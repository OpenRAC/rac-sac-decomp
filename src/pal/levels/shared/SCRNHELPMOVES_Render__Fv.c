/* SCRNHELPMOVES_Render__Fv -- 460 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the help-moves screen: the three captions around their boxes, the
 * pause menu, and the text window and slot for the highlighted entry.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C3B60.c.
 */
typedef struct HUD_BoundingBox16 {
    short x;                    /* 0x00 */
    char pad_02[6];             /* 0x02 */
    unsigned short u4;          /* 0x08 */
    char pad_0A[2];             /* 0x0A */
    unsigned short u6;          /* 0x0C */
    char pad_0E[2];             /* 0x0E */
} HUD_BoundingBox16;

typedef struct Item {
    char pad00[0xD0];
    int strId;
    int hasSlot;
} Item;

typedef struct Window {
    char pad00[0x14];
    char *text;
} Window;

typedef struct Player {
    char pad00[0x574];
    struct { char pad00[0x44]; int mode; } *state;
} Player;

extern char D_L01_003A6790[];
extern Window D_L01_003A6838;
extern Item *D_L01_00262924;
extern Player *g_pActivePlayer;

extern void HUD_DrawScreen__FUiUif(unsigned int a, unsigned int b, float c);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, HUD_BoundingBox16 *box, float f);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, char *s);
extern void HUD_FontPrintRight__FssPCc(short x, short y, char *s);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, char *s);
extern void HUD_SetUseEncodedTextColorTo__Fb(int b);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(void *menu);
extern Item *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(void *menu);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(Window *w);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(Window *w);
extern void BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(unsigned int slot, HUD_BoundingBox16 *box, unsigned int color);

void SCRNHELPMOVES_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    Item *item;

    HUD_DrawScreen__FUiUif(0x24, 0xFFFFFFFFu, 0.0f);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x104, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.u6, GetStr__Fi(0x76C));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x106, &box, 0.0f);
    HUD_FontPrintRight__FssPCc(box.u4, box.u6, GetStr__Fi(0x6C9));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x100, &box, 0.0f);
    HUD_FontPrintLeft__FssPCc(box.x, box.u6, GetStr__Fi(0x76D));
    HUD_SetUseEncodedTextColorTo__Fb(0);
    PAUSEMENU_Render__FP10tPAUSEMENU(D_L01_003A6790);
    HUD_SetUseEncodedTextColorTo__Fb(1);
    item = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(D_L01_003A6790);
    if (item != 0) {
        D_L01_003A6838.text = GetStr__Fi(item->strId);
        if (D_L01_00262924 != item) {
            HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003A6838);
            D_L01_00262924 = item;
        }
        if (g_pActivePlayer->state->mode == 2 || g_pActivePlayer->state->mode == 3) {
            HUD_SetUseEncodedTextColorTo__Fb(0);
        }
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003A6838);
        HUD_SetUseEncodedTextColorTo__Fb(1);
        if (item->hasSlot != 0) {
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x105, &box, 0.0f);
            BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(0, &box, 0xFFFFFFFFu);
        }
    }
}
