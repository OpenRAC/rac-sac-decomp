/* SCRNRATCHETARENA_Render__Fv -- 1224 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the arena challenge screen: help line, title, challenge picture, reward,
 * the description of the selected challenge and the challenge menu.
 */

typedef unsigned int u32;

typedef struct { int left, top, right, bottom; } HUD_BoundingBox16;
typedef struct { u32 id[3]; } HelpLine;
typedef struct PLAYER PLAYER;

typedef struct {
    int type;             /* 0x00 */
    int bolts;            /* 0x04 */
    unsigned int gadget;  /* 0x08 */
    unsigned int mod;     /* 0x0C */
} ArenaReward;

typedef struct {
    int firstText;        /* 0x00 */
    unsigned int level;   /* 0x04 */
    ArenaReward *reward;  /* 0x08 */
} ArenaScreenVars;

typedef struct {
    char pad_00[0x10];
    int name;             /* 0x10 */
} ItemDef;

typedef struct {
    char pad_00[0x14];
    const char *text;     /* 0x14 */
    char pad_18[0x28];
} tFontPrintWindowData;

typedef struct {
    char pad_00[0xD0];
    unsigned int text;    /* 0xD0 */
} MenuItem;

typedef struct { char pad_00[0xA8]; } tPAUSEMENU;

extern const HelpLine D_L01_002A0230;
extern const char D_L01_002A0240[];
extern const char D_L01_002A0250[];
extern const char D_L01_0029D9D0[];
extern unsigned char D_L01_00263760;
extern int D_L01_0026375C;
extern MenuItem *D_L01_00263764;
extern ArenaScreenVars D_L01_003A9260;
extern tPAUSEMENU D_L01_003A9270;
extern tFontPrintWindowData D_L01_003A9318;
extern PLAYER *g_pActivePlayer;

extern void *memset(void *dst, int value, u32 size);
extern char *strcat(char *, const char *);
extern int sprintf(char *out, const char *format, ...);
extern char *GetStr__Fi(int id);
extern void HUD_DrawScreen__FUiUif(unsigned int screen, unsigned int color, float time);
extern int HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(HUD_BoundingBox16 *box, unsigned int first, unsigned int second, float timeA, float timeB);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(const unsigned int *ids, HUD_BoundingBox16 *box, float *time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(unsigned int slot, HUD_BoundingBox16 *box, unsigned int color);
extern void HUD_DrawRectangle__FUiffUiUiUiUif(unsigned int widget, float scaleX, float scaleY, unsigned int colorA, unsigned int colorB, unsigned int colorC, unsigned int colorD, float time);
extern void Arena_ScaleReward__FP11ArenaRewardT0Ui(ArenaReward *out, ArenaReward *reward, unsigned int level);
extern ItemDef *GADGET_GetModDef__FUi(unsigned int mod);
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern void WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(PLAYER *player, char *out, unsigned int gadget, unsigned int level, int full, unsigned int size);
extern MenuItem *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void PAUSEMENU_Render__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern void HUD_FontPrintWindow__FssssP20tFontPrintWindowData(short x, short y, short width, short height, tFontPrintWindowData *window);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window);

void SCRNRATCHETARENA_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    HelpLine help;
    MenuItem *item;

    HUD_DrawScreen__FUiUif(0x1D, 0xFFFFFFFF, 0.0f);
    help = D_L01_002A0230;
    HUD_MergeBB__FP17HUD_BoundingBox16UiUiff(&box, 0xC1, 0xB4, 0.0f, 0.0f);
    {
        char text[32];

        if (D_L01_00263760) {
            memset(text, 0, sizeof(text));
            strcat(text, GetStr__Fi(0x6B0));
            strcat(text, D_L01_002A0240);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBB, &box, 0.0f);
            HUD_FontPrintLeft__FssPCc(box.left, box.bottom, text);
        } else {
            HUD_PrintHelpLineLeft__FPCUiP17HUD_BoundingBox16Pf(help.id, &box, 0);
        }
    }

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBF, &box, 0.0f);
    HUD_FontPrintCenter__FssPCc(GetCenterX__17HUD_BoundingBox16(&box), box.bottom,
                                GetStr__Fi(D_L01_0026375C ? D_L01_0026375C : 0x3E8));

    if (D_L01_003A9260.reward) {
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xB9, &box, 0.0f);
        BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(0, &box, 0xFFFFFFFF);
    } else {
        HUD_DrawRectangle__FUiffUiUiUiUif(0xB9, 1.0f, 1.0f, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000, 0.0f);
    }

    {
        char rewardText[256];

        memset(rewardText, 0, sizeof(rewardText));
        if (D_L01_003A9260.reward) {
            ArenaReward reward;

            Arena_ScaleReward__FP11ArenaRewardT0Ui(&reward, D_L01_003A9260.reward, D_L01_003A9260.level);
            switch (reward.type) {
            case 0:
                sprintf(rewardText, GetStr__Fi(0x3EC), reward.bolts);
                break;
            case 1:
                sprintf(rewardText, GetStr__Fi(0x3ED), GetStr__Fi(GADGET_GetModDef__FUi(reward.mod)->name));
                break;
            case 2: {
                char name[128];
                unsigned int gadget = reward.gadget;
                PLAYER *player = g_pActivePlayer;

                WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(player, name, gadget, GADGET_GetCurrentPowerLevel__FUi(gadget), 0, sizeof(name));
                sprintf(rewardText, GetStr__Fi(0x3ED), name);
                break;
            }
            case 3:
                sprintf(rewardText, GetStr__Fi(0x3EE));
                break;
            default:
                rewardText[0] = 0;
                break;
            }
        }

        item = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A9270);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBE, &box, 0.0f);
        {
            tFontPrintWindowData window;

            HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&window, GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
                                                                                GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box), 0x40602020);
            window.text = rewardText;
            HUD_FontPrintWindow__FssssP20tFontPrintWindowData(GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box) - 4,
                                                             GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box) + 6, &window);
        }
    }

    if (item) {
        if (item->text == 0xFFFFFFFF)
            D_L01_003A9318.text = D_L01_0029D9D0;
        else
            D_L01_003A9318.text = GetStr__Fi(D_L01_003A9260.firstText + item->text);
        if (D_L01_00263764 != item) {
            HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(&D_L01_003A9318);
            D_L01_00263764 = item;
        }
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&D_L01_003A9318);
        if (item->text != 0xFFFFFFFF) {
            char levelText[256];

            sprintf(levelText, D_L01_002A0250, GetStr__Fi(0x3F0), D_L01_003A9260.level);
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBD, &box, 0.0f);
            HUD_FontPrintLeft__FssPCc(box.left, box.bottom, levelText);
        }
    }
    PAUSEMENU_Render__FP10tPAUSEMENU(&D_L01_003A9270);
}
