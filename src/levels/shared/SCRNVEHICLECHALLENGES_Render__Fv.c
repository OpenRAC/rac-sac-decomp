/* SCRNVEHICLECHALLENGES_Render__Fv -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the vehicle challenge screen: the title, the picture and the description
 * of the selected challenge, its requirement when it is locked, and the menu.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct PrintWrapDesc {
    int field_00[8];
} PrintWrapDesc;

typedef struct tFontPrintWindowData {
    char pad_00[0x14];
    const char *text;               /* 0x14 */
    char pad_18[0x24];
} tFontPrintWindowData;

typedef struct HelpLine {
    unsigned int entries[3];        /* 0x00 */
} HelpLine;

typedef struct PauseMenuItem {
    char pad_00[0xD0];
    int index;                      /* 0xD0 */
    int unlocked;                   /* 0xD4 */
} PauseMenuItem;

typedef struct tPAUSEMENU {
    char pad_00[0xA4];
} tPAUSEMENU;

typedef struct ChallengeSet {
    int field_00;                   /* 0x00 */
    int firstDescription;           /* 0x04 */
    char pad_08[0xC];
    unsigned int *pictures;         /* 0x14 */
} ChallengeSet;

typedef struct ChallengeTotals {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    int field_08;                   /* 0x08 */
    int field_0C;                   /* 0x0C */
} ChallengeTotals;

extern tPAUSEMENU D_L01_003AA380;
extern const HelpLine D_L01_002A0230;
extern const char D_L01_002A0250[];
extern ChallengeSet *D_L01_00268368;
extern PauseMenuItem *D_L01_0026836C;
extern ChallengeTotals D_L01_003AA370;
extern tFontPrintWindowData D_L01_003AA428;

extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern int HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(HUD_BoundingBox16 *box, unsigned int first, unsigned int second,
                                                    float firstTime, float secondTime);
extern int HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(const unsigned int *entries, HUD_BoundingBox16 *box,
                                                              float *width);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern PauseMenuItem *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void BACKG_TEXTSTREAMER_RequestLoad__FUiUi(unsigned int slot, unsigned int texture);
extern int BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(unsigned int slot, HUD_BoundingBox16 *box,
                                                                  unsigned int color);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(PrintWrapDesc *desc, unsigned short width, char *text);
extern void HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(const PrintWrapDesc *desc, short x, short y, const char *text);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(tPAUSEMENU *menu);

void SCRNVEHICLECHALLENGES_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    HelpLine help;
    PauseMenuItem *item;
    PauseMenuItem *current;

    HUD_DrawScreen__FUiUif(0x1D, 0xFFFFFFFF, 0.0f);
    help = D_L01_002A0230;
    HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(&box, 0xC1, 0xB4, 0.0f, 0.0f);
    HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(help.entries, &box, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBF, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x121E));

    current = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003AA380);
    if (current != 0) {
        BACKG_TEXTSTREAMER_RequestLoad__FUiUi(0, D_L01_00268368->pictures[current->index]);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xB9, &box, 0.0f);
        BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(0, &box, 0xFFFFFFFF);
    }

    item = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003AA380);
    if (item != 0 && item->unlocked == 0) {
        char text[0x100];
        PrintWrapDesc wrap;
        char total[0x100];

        sprintf(text, GetStr__Fi(0x3EC), D_L01_003AA370.field_0C);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBE, &box, 0.0f);
        HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(&wrap, GetWidth__17HUD_BoundingBox16(&box), text);
        HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(&wrap, GetCenterX__17HUD_BoundingBox16(&box),
                                                   GetCenterY__17HUD_BoundingBox16(&box), text);
        D_L01_003AA428.text = GetStr__Fi(D_L01_00268368->firstDescription + item->index);
        if (D_L01_0026836C != item) {
            HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003AA428);
            D_L01_0026836C = item;
        }
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003AA428);
        sprintf(total, D_L01_002A0250, GetStr__Fi(0x3F0), D_L01_003AA370.field_04);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBD, &box, 0.0f);
        HUD_FontPrintLeft__FssPCc(box.left, box.bottom, total);
    }
    PAUSEMENU_Render__FP10tPAUSEMENU(&D_L01_003AA380);
}
