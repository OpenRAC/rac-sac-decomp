/* SCRNGADGETBOTARENA_Render__Fv -- 744 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the gadget bot arena menu: help line, title, preview picture of the chosen challenge,
 * its reward, description and score, and the menu itself.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct PrintWrapDesc { int words[8]; } PrintWrapDesc;

typedef struct tFontPrintWindowData {
    int left, top, right, bottom;   /* 0x00 */
    short marginX, marginY;         /* 0x10 */
    const char *text;               /* 0x14 */
    char pad_18[0x3C];
} tFontPrintWindowData;

typedef struct ArenaMenuNode {
    char pad_00[0xD0];
    int challenge;                  /* 0xD0 */
    int isExit;                     /* 0xD4 */
    int available;                  /* 0xD8 */
    int score;                      /* 0xDC */
} ArenaMenuNode;

typedef struct ArenaInfo {
    int unk_00;
    int firstTitle;                 /* 0x04 */
    char pad_08[0xC];
    unsigned int *pictures;         /* 0x14 */
} ArenaInfo;

typedef struct HelpLine { unsigned int ids[3]; } HelpLine;

typedef struct tPAUSEMENU { char pad_00[0xA8]; } tPAUSEMENU;

extern tPAUSEMENU D_L01_003A9380;
extern const HelpLine D_L01_002A0230;
extern ArenaInfo *D_L01_002637A8;
extern ArenaMenuNode *D_L01_002637AC;
extern tFontPrintWindowData D_L01_003A9428;
extern int D_L01_003A9374;
extern const char D_L01_002A0258[];
extern const char D_L01_002A0250[];
extern int G_levelId;

extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern void HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(HUD_BoundingBox16 *box, unsigned int first, unsigned int second, float time1, float time2);
extern int HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(const unsigned int *ids, HUD_BoundingBox16 *box, float *widths);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern ArenaMenuNode *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void BACKG_TEXTSTREAMER_RequestLoad__FUiUi(unsigned int slot, unsigned int picture);
extern int BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(unsigned int slot, HUD_BoundingBox16 *box, unsigned int color);
extern unsigned int GadgetBotGlobal_GetBoltRewardForChallenge__FUiUi(unsigned int challenge, unsigned int level);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(PrintWrapDesc *desc, unsigned short width, char *text);
extern void HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(const PrintWrapDesc *desc, short x, short y, const char *text);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(tPAUSEMENU *menu);

void SCRNGADGETBOTARENA_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    HelpLine help;
    ArenaMenuNode *current;
    ArenaMenuNode *node;
    unsigned int challenge;

    HUD_DrawScreen__FUiUif(0x1D, 0xFFFFFFFF, 0.0f);
    help = D_L01_002A0230;
    HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(&box, 0xC1, 0xB4, 0.0f, 0.0f);
    HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(help.ids, &box, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBF, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom, GetStr__Fi(0x11F8));
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xB9, &box, 0.0f);

    current = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A9380);
    if (current != 0) {
        BACKG_TEXTSTREAMER_RequestLoad__FUiUi(0, D_L01_002637A8->pictures[current->challenge]);
        BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(0, &box, 0xFFFFFFFF);
    }

    node = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A9380);
    challenge = node->challenge;
    if (node != 0 && !node->isExit) {
        unsigned int reward = GadgetBotGlobal_GetBoltRewardForChallenge__FUiUi(challenge, G_levelId);

        if (reward != 0) {
            char text[0x100];
            PrintWrapDesc wrap;

            sprintf(text, D_L01_002A0258, GetStr__Fi(0x11FA), reward, GetStr__Fi(0x7C6));
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBE, &box, 0.0f);
            HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(&wrap, GetWidth__17HUD_BoundingBox16(&box), text);
            HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(&wrap, GetCenterX__17HUD_BoundingBox16(&box),
                                                      GetCenterY__17HUD_BoundingBox16(&box), text);
        }

        D_L01_003A9428.text = GetStr__Fi(D_L01_002637A8->firstTitle + node->challenge);
        if (D_L01_002637A8->firstTitle + node->challenge == 0x1206)
            HUD_SetUseEncodedTextColorTo__Fb(0);
        if (D_L01_002637AC != node) {
            HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003A9428);
            D_L01_002637AC = node;
        }
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003A9428);
        HUD_SetUseEncodedTextColorTo__Fb(1);

        {
            char scoreText[0x100];

            sprintf(scoreText, D_L01_002A0250, GetStr__Fi(0x3F0), D_L01_003A9374);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBD, &box, 0.0f);
            HUD_FontPrintLeft__FssPCc(box.left, box.bottom, scoreText);
        }
    }
    PAUSEMENU_Render__FP10tPAUSEMENU(&D_L01_003A9380);
}
