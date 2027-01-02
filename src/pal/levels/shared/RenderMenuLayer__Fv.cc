/* RenderMenuLayer__Fv -- 1852 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the menus on top of the galaxy map: either the list of mission types with its help line and
 * the description of the selected type, or the page of the selected type with its stages, its list
 * of challenges, the titanium bolts and code pieces found there, and the text of the selected
 * line. The text of the current mission stands below.
 * Behind the menus the length of the first list is read once more, and when it is not zero the
 * mission of its selected line is taken as the one to show; the current mission replaces it before
 * it is read. The compiler removed both reads. In the retail code they only show in a saved register
 * that is stored and restored without any use, and in the register that holds the address of that
 * length at the start.
 * On the page of a type its name is also asked for in front of the bolts, and that text is not
 * used; the retail code has the call. The test of the selected line stands behind its first use.
 */

extern "C" {

typedef struct HUD_BoundingBox16 {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    char pad_00[0x14];
    char *text;                     /* 0x14 */
    char pad_18[0x40];
} tFontPrintWindowData;

typedef struct PrintWrapDesc {
    char pad_00[0xC];
    unsigned int lineCount;         /* 0x0C */
    unsigned char start[6];         /* 0x10 */
    unsigned char length[6];        /* 0x16 */
} PrintWrapDesc;

typedef struct tPAUSEMENU tPAUSEMENU;

typedef struct Mission {
    char pad_00[4];
    int text;                       /* 0x04 */
    char pad_08[0x28];
    unsigned int level;             /* 0x30 */
    char pad_34[4];
    int type;                       /* 0x38: the text of the mission type */
} Mission;

typedef struct MenuNode {
    char pad_00[0xD0];
    Mission *mission;               /* 0xD0 */
    int text;                       /* 0xD4 */
    unsigned int icon;              /* 0xD8 */
} MenuNode;

typedef struct HelpLine {
    unsigned int parts[3];
} HelpLine;

/* The number of mission types in the first list. */
extern int D_L01_0025EF0C;
/* The page: 0 for the list of mission types, else the stages of one type. */
extern int D_L01_0025EF08;
extern unsigned char D_L01_0025EF04;
/* The current mission. */
extern Mission *D_L01_0025EF00;
extern unsigned char D_L01_00262320;
extern unsigned char D_L01_00262321;
extern const HelpLine D_L01_002A0088;
extern const char D_L01_0029FB68[];
/* The lists of mission types, of stages and of challenges. */
extern tPAUSEMENU D_L01_003A6350;
extern tPAUSEMENU D_L01_003A63F8;
extern tPAUSEMENU D_L01_003A64A0;
extern tFontPrintWindowData D_L01_003A6558;

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void HUD_SetGuWidgetRenderState__Fv(void);
extern MenuNode *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern HUD_BoundingBox16 *HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(HUD_BoundingBox16 *box, unsigned int first,
                                                                  unsigned int second, float firstTime,
                                                                  float secondTime);
extern int HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(const unsigned int *line, HUD_BoundingBox16 *box,
                                                             float *scale);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern void HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(unsigned int icon, HUD_BoundingBox16 *box,
                                                             unsigned int color);
extern char *GetStr__Fi(int id);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x,
                                                                              short y, short width, short height,
                                                                              unsigned int color);
extern void HUD_FontPrintWindow__FssssP20tFontPrintWindowData(short x, short y, short width, short height,
                                                             tFontPrintWindowData *window);
extern int BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(unsigned int slot, HUD_BoundingBox16 *box,
                                                                unsigned int color);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern unsigned int GLOBALVARS_GetTotalAlienCodeCount__FUi(unsigned int level);
extern unsigned int GLOBALVARS_GetFoundAlienCodeCount__FUi(unsigned int level);
extern unsigned int GLOBALVARS_GetTotalTitaniumBoltCount__FUi(unsigned int level);
extern unsigned int GLOBALVARS_GetFoundTitaniumBoltCount__FUi(unsigned int level);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);
extern void HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(PrintWrapDesc *desc, unsigned short width, char *text);
extern void HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(const PrintWrapDesc *desc, short x, short y, const char *text);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_DisableScissoring__Fv(void);
}

extern "C" void RenderMenuLayer__Fv(void)
{
    HUD_BoundingBox16 box;
    int replay = GLOBALVARS_IsInReplayMode__Fv();

    HUD_SetGuWidgetRenderState__Fv();
    if (D_L01_0025EF0C != 0) {
        MenuNode *node = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A6350);

        if (D_L01_0025EF08 == 0) {
            HUD_BoundingBox16 *area;
            HelpLine line;

            HUD_FontSetColor__FUi(0xFFFFFFFF);
            line = D_L01_002A0088;
            if (D_L01_00262321)
                line.parts[1] = 0;
            area = HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(&box, 0xD0, 0xD3, 0.0f, 0.0f);
            HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(line.parts, area, 0);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xD5, &box, 0.0f);
            HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(node->icon, &box, 0xFFFFFFFF);
            HUD_FontSetColor__FUi(0xFFFFAAAA);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xDD, &box, 0.0f);
            HUD_FontPrintLeft__FssPCc(box.left, box.bottom, GetStr__Fi(0x72D));
            PAUSEMENU_Render__FP10tPAUSEMENU(&D_L01_003A6350);
            if (node != 0) {
                tFontPrintWindowData window;

                HUD_FontSetColor__FUi(0xFFFFFFFF);
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xEA, &box, 0.0f);
                HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
                    &window, GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
                    GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box), 0x40602020);
                window.text = GetStr__Fi(node->text);
                HUD_FontPrintWindow__FssssP20tFontPrintWindowData(
                    GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
                    GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box), &window);
            }
        } else {
            MenuNode *missionNode = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A63F8);
            Mission *mission = missionNode->mission;

            HUD_FontSetColor__FUi(0xFFFFFFFF);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xEC, &box, 0.0f);
            HUD_FontPrintCenter__FssPCc(box.left, box.bottom, GetStr__Fi(0x736));
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xEB, &box, 0.0f);
            HUD_FontPrintCenter__FssPCc(box.left, box.bottom, GetStr__Fi(0x737));
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xD5, &box, 0.0f);
            BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(1, &box, 0xFFFFFFFF);
            HUD_DrawScreen__FUiUif(D_L01_0025EF04 ? 0x1E : 0x20, 0xFFFFFFFF, 0.0f);
            if (replay && GLOBALVARS_GetTotalAlienCodeCount__FUi(mission->level) != 0 && mission->type == 0x15E2) {
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xEE, &box, 0.0f);
                HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(0x70, &box, 0xFFFFFFFF);
            }
            HUD_SetUseEncodedTextColorTo__Fb(0);
            HUD_FontSetColor__FUi(0xFFFFAAAA);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xF1, &box, 0.0f);
            HUD_FontPrintLeft__FssPCc(box.left, box.bottom, GetStr__Fi(mission->type));
            HUD_SetUseEncodedTextColorTo__Fb(1);
            PAUSEMENU_Render__FP10tPAUSEMENU(&D_L01_003A63F8);
            if (D_L01_0025EF04) {
                HUD_FontSetColor__FUi(0xFFFFAAAA);
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xC7, &box, 0.0f);
                HUD_FontPrintLeft__FssPCc(box.left, box.bottom, GetStr__Fi(0x43A));
                if (D_L01_00262320) {
                    char *text = GetStr__Fi(0x162A);
                    HUD_BoundingBox16 textBox;
                    PrintWrapDesc wrap;

                    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xC8, &textBox, 0.0f);
                    HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(&wrap, GetWidth__17HUD_BoundingBox16(&textBox), text);
                    HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(&wrap, GetCenterX__17HUD_BoundingBox16(&textBox),
                                                              GetCenterY__17HUD_BoundingBox16(&textBox), text);
                } else {
                    PAUSEMENU_Render__FP10tPAUSEMENU(&D_L01_003A64A0);
                }
            }
            if (missionNode != 0) {
                unsigned int total;

                HUD_FontSetColor__FUi(0xFFFFFFFF);
                total = GLOBALVARS_GetTotalTitaniumBoltCount__FUi(mission->level);
                if (total != 0 && !(mission->level == 11 && mission->type == 0x15E3) &&
                    !(mission->level == 4 && mission->type == 0x15E4)) {
                    unsigned int found;
                    char text[16];

                    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xF3, &box, 0.0f);
                    HUD_DrawIconSimpleArea__FUiP17HUD_BoundingBox16Ui(1, &box, 0xFFFFFFFF);
                    GetStr__Fi(mission->type);
                    found = GLOBALVARS_GetFoundTitaniumBoltCount__FUi(mission->level);
                    sprintf(text, D_L01_0029FB68, found, total);
                    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xF2, &box, 0.0f);
                    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box), text);
                }
                if (replay && mission->type == 0x15E2) {
                    total = GLOBALVARS_GetTotalAlienCodeCount__FUi(mission->level);
                    if (total != 0) {
                        unsigned int found;
                        char text[16];

                        found = GLOBALVARS_GetFoundAlienCodeCount__FUi(mission->level);
                        sprintf(text, D_L01_0029FB68, found, total);
                        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xED, &box, 0.0f);
                        HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box), text);
                    }
                }
                HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xEA, &box, 0.0f);
                HUD_FontPrintWindow__FssssP20tFontPrintWindowData(
                    GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
                    GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box) - 6, &D_L01_003A6558);
            }
        }

        /* The mission whose text stands at the bottom. */
        Mission *shown;

        if (D_L01_0025EF0C != 0)
            shown = node->mission;
        HUD_FontSetColor__FUi(0xFF0080FF);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xD7, &box, 0.0f);
        HUD_FontPrintLeft__FssPCc(box.left, box.bottom, GetStr__Fi(0x162B));
        if (D_L01_0025EF00 != 0) {
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xD6, &box, 0.0f);
            shown = D_L01_0025EF00;
            HUD_FontPrintLeft__FssPCc(box.left, box.bottom, GetStr__Fi(shown->text));
        }
        HUD_DisableScissoring__Fv();
    }
}
