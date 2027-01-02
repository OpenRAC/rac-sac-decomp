/* SCRNMISSIONS_Render__Fv -- 596 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the missions screen: the title text, the selected mission's slot
 * images, its description window, the pause menu, the footer text and the
 * mission's planet name window.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C4BD0.c.
 */
struct HudBox {
    int left;                /* 0x00 */
    int top;                 /* 0x04 */
    int right;               /* 0x08 */
    int bottom;              /* 0x0C */
};

struct PauseItemRef {
    char pad0[0xD0];
    int textId;              /* 0xD0 */
    int idx;                 /* 0xD4 */
};

struct Mission {
    char pad00[0x30];
    int planet;              /* 0x30 */
    char pad34[0x14];
    int f_48;                /* 0x48 */
};

struct FontWindow {
    char pad00[0x14];
    int text;                /* 0x14 */
};

extern char D_L01_003A6990[];
extern struct Mission *pMissionBuffer[];
extern struct FontWindow D_L01_003A6A38;
extern struct FontWindow D_L01_003A6A90;
extern struct PauseItemRef *D_L01_00263064;

extern void HUD_DrawScreen__FUiUif(unsigned int id, unsigned int b, float f);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, struct HudBox *box, float f);
extern int GetCenterX__17HUD_BoundingBox16(struct HudBox *box);
extern int GetCenterY__17HUD_BoundingBox16(struct HudBox *box);
extern int GetWidth__17HUD_BoundingBox16(struct HudBox *box);
extern int GetHeight__17HUD_BoundingBox16(struct HudBox *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, char *str);
extern void HUD_FontPrintRight__FssPCc(short x, short y, char *str);
extern void HUD_FontPrintWindow__FssssP20tFontPrintWindowData(short x, short y, short w, short h, struct FontWindow *win);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(struct FontWindow *win);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(struct FontWindow *win);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(char *menu);
extern struct PauseItemRef *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(char *menu);
extern int BACKG_TEXTSTREAMER_GetSlotStatus__FUi(unsigned int slot);
extern void BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(unsigned int slot, struct HudBox *box, unsigned int c);
extern char *GAMELOCDBASE_GetCitPlanName__FUib(unsigned int id, int flag);

void SCRNMISSIONS_Render__Fv(void)
{
    struct HudBox box;
    struct HudBox box2;
    struct PauseItemRef *item;
    struct Mission *mission;
    short x;
    short y;
    short x2;
    short y2;

    HUD_DrawScreen__FUiUif(0x2A, 0xFFFFFFFF, 0.0f);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1AD, &box, 0.0f);
    x = GetCenterX__17HUD_BoundingBox16(&box);
    y = box.bottom;
    HUD_FontPrintCenter__FssPCc(x, y, GetStr__Fi(0x746));

    item = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(D_L01_003A6990);
    if (item != 0) {
        mission = pMissionBuffer[item->idx];
        if (BACKG_TEXTSTREAMER_GetSlotStatus__FUi(0) == 5) {
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1A8, &box, 0.0f);
            BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(0, &box, 0xFFFFFFFF);
        }
        if (mission->f_48 != 0) {
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1AC, &box, 0.0f);
            BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(1, &box, 0xFFFFFFFF);
        }
        D_L01_003A6A38.text = (int)GetStr__Fi(item->textId);
        if (D_L01_00263064 != item) {
            HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003A6A38);
            D_L01_00263064 = item;
        }
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003A6A38);
    }

    PAUSEMENU_Render__FP10tPAUSEMENU(D_L01_003A6990);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1A2, &box, 0.0f);
    x2 = box.right;
    y2 = box.bottom;
    HUD_FontPrintRight__FssPCc(x2, y2, GetStr__Fi(0x6C9));

    if (item != 0) {
        mission = pMissionBuffer[item->idx];
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1A8, &box2, 0.0f);
        D_L01_003A6A90.text = (int)GAMELOCDBASE_GetCitPlanName__FUib(mission->planet, 0);
        HUD_FontPrintWindow__FssssP20tFontPrintWindowData(
            GetCenterX__17HUD_BoundingBox16(&box2),
            GetCenterY__17HUD_BoundingBox16(&box2) - 4,
            GetWidth__17HUD_BoundingBox16(&box2),
            GetHeight__17HUD_BoundingBox16(&box2),
            &D_L01_003A6A90);
    }
}
