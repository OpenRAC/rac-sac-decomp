/* func_L01_0A2C78 -- 904 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the menu of Gadgetbot challenges of the level: new ones first, then the
 * played ones, then the locked ones in grey.
 */

typedef struct HUD_BoundingBox16 {
    int left;              /* 0x0 */
    int top;               /* 0x4 */
    int right;             /* 0x8 */
    int bottom;            /* 0xC */
} HUD_BoundingBox16;

typedef struct tPAUSEMENU {
    void **items;          /* 0x00 */
    unsigned int numItems; /* 0x04 */
    char pad_08[0xC];
    unsigned int flags;    /* 0x14 */
} tPAUSEMENU;

typedef struct ChallengeMenuInfo {
    char pad_00[0xC];
    unsigned int textStart; /* 0x0C */
} ChallengeMenuInfo;

extern int G_levelId;
extern void PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(tPAUSEMENU *menu, unsigned char *buffer, unsigned int size, unsigned int flags);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(tPAUSEMENU *menu, short left, short top, short right, short bottom);
extern int PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(tPAUSEMENU *menu, int active, int show);
extern int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(tPAUSEMENU *menu, unsigned int text, unsigned int id, unsigned int type, unsigned int enabled, unsigned int count, int f, unsigned int g, unsigned int h);
extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern int PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(tPAUSEMENU *menu, unsigned int item, unsigned int subnode, unsigned int color, unsigned int selectedColor, unsigned int disabledColor, int blink);
extern int PAUSEMENU_SetTextUseSubnodeColor__FP10tPAUSEMENUUiUib(tPAUSEMENU *menu, unsigned int item, unsigned int subnode, int use);
extern int PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int item);
extern unsigned int GadgetBotGlobal_GetNumChallenges__FUi(unsigned int level);
extern unsigned int GadgetBotGlobal_GetSectionPlayedCount__FUiUi(unsigned int section, unsigned int level);
extern int GadgetBotGlobal_IsSectionLocked__FUiUi(unsigned int section, unsigned int level);
extern tPAUSEMENU D_L01_003A9380;
extern ChallengeMenuInfo *D_L01_002637A8;
extern unsigned char *D_L01_002637A4;

void func_L01_0A2C78(void)
{
    HUD_BoundingBox16 box;
    unsigned int firstItem = 0;
    unsigned int numAdded = 0;
    unsigned int total = GadgetBotGlobal_GetNumChallenges__FUi(G_levelId);
    unsigned int textStart = D_L01_002637A8->textStart;
    unsigned int selected;

    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(&D_L01_003A9380, D_L01_002637A4, 0x2031C, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBC, &box, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A9380, box.left, box.top, box.right, box.bottom);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A9380, 0xC3, 0xC2);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A9380, 0x40602020, 0xFFB07050);
    PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A9380, 1, 1);

    if (GadgetBotGlobal_GetSectionPlayedCount__FUiUi(0, G_levelId) != 0) {
        firstItem = 1;
        PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A9380, 0x11F9, 0, 1, 1, 0, 0, 0, 0xFFFFFFFF);
        numAdded = 1;
    }

    selected = firstItem;
    {
        unsigned int i;

        for (i = 0; i < total; i++) {
            if (GadgetBotGlobal_GetSectionPlayedCount__FUiUi(i, G_levelId) == 0 && GadgetBotGlobal_IsSectionLocked__FUiUi(i, G_levelId) == 0) {
                if (i == 0) {
                    selected = numAdded;
                }
                PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A9380, textStart + i, i, 0, 1, 0, 0, 0, 0xFFFFFFFF);
                numAdded++;
            }
        }
    }
    {
        unsigned int i;

        for (i = 0; i < total; i++) {
            unsigned int count = GadgetBotGlobal_GetSectionPlayedCount__FUiUi(i, G_levelId);
            if (count != 0 && GadgetBotGlobal_IsSectionLocked__FUiUi(i, G_levelId) == 0) {
                if (i == 0) {
                    selected = numAdded;
                }
                PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A9380, textStart + i, i, 0, 1, count, 0, 4, 0xFFFFFFFF);
                numAdded++;
            }
        }
    }
    {
        unsigned int i;

        for (i = 0; i < total; i++) {
            if (GadgetBotGlobal_IsSectionLocked__FUiUi(i, G_levelId) != 0) {
                PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A9380, textStart + i, i, 0, 0, 0, 0, 0, 0xFFFFFFFF);
            }
        }
    }

    D_L01_003A9380.flags |= 0x10;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A9380);

    if (firstItem != 0) {
        PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(&D_L01_003A9380, 0, 0, 0xFF0080FF, 0xFF0080FF, 0xFF0080FF, 0);
        PAUSEMENU_SetTextUseSubnodeColor__FP10tPAUSEMENUUiUib(&D_L01_003A9380, 0, 0, 1);
    }
    {
        unsigned int i;

        for (i = 0; i < total; i++) {
            if (GadgetBotGlobal_IsSectionLocked__FUiUi(i, G_levelId) != 0) {
                PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(&D_L01_003A9380, i + firstItem, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                PAUSEMENU_SetTextUseSubnodeColor__FP10tPAUSEMENUUiUib(&D_L01_003A9380, i + firstItem, 0, 1);
            }
        }
    }
    PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(&D_L01_003A9380, selected);
}
