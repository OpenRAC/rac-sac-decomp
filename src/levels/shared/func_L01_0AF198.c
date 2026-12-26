/* func_L01_0AF198 -- 920 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the pause menu with the challenges of the current level: an entry that
 * plays them all when the whole section was played, then the new challenges, the
 * played ones and the locked ones, which are greyed out.
 */

typedef struct HUD_BoundingBox16 {
    int left;                               /* 0x00 */
    int top;                                /* 0x04 */
    int right;                              /* 0x08 */
    int bottom;                             /* 0x0C */
} HUD_BoundingBox16;

typedef struct tPAUSEMENU {
    char pad_00[0x14];
    unsigned int flags;                     /* 0x14 */
} tPAUSEMENU;

typedef struct ChallengeInfo {
    int unk_00;
    int first;                              /* 0x04 */
    int last;                               /* 0x08 */
    unsigned int firstText;                 /* 0x0C */
} ChallengeInfo;

extern int G_levelId;
extern unsigned char *D_L01_00268364;
extern ChallengeInfo *D_L01_00268368;
extern tPAUSEMENU D_L01_003AA380;

extern void VehicleChallengeGlobal_SetSectionLocked__FbUiUi(int locked, unsigned int section, unsigned int level);
extern int VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(unsigned int section, unsigned int level);
extern int VehicleChallengeGlobal_IsSectionLocked__FUiUi(unsigned int section, unsigned int level);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern void PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(tPAUSEMENU *menu, unsigned char *buffer, unsigned int size, unsigned int flags);
extern int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(tPAUSEMENU *menu, short left, short top, short right, short bottom);
extern int PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(tPAUSEMENU *menu, int active, int show);
extern int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(tPAUSEMENU *menu, unsigned int text, unsigned int id, unsigned int c, unsigned int enabled, unsigned int count, int f, unsigned int g, unsigned int color);
extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern int PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(tPAUSEMENU *menu, unsigned int item, unsigned int subnode, unsigned int color, unsigned int selectedColor, unsigned int disabledColor, int blink);
extern int PAUSEMENU_SetTextUseSubnodeColor__FP10tPAUSEMENUUiUib(tPAUSEMENU *menu, unsigned int item, unsigned int subnode, int use);
extern int PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int item);

void func_L01_0AF198(void)
{
    HUD_BoundingBox16 box;
    int hasPlayAll = 0;
    unsigned int numItems = 0;
    unsigned int count = D_L01_00268368->last - D_L01_00268368->first + 1;
    unsigned int firstText = D_L01_00268368->firstText;
    unsigned int selected;
    unsigned int i;
    unsigned int item;

    VehicleChallengeGlobal_SetSectionLocked__FbUiUi(0, 0, G_levelId);
    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(&D_L01_003AA380, D_L01_00268364, 0x2031C, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBC, &box, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003AA380, box.left, box.top, box.right, box.bottom);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003AA380, 0xC3, 0xC2);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003AA380, 0x40602020, 0xFFB07050);
    PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003AA380, 1, 1);

    if (VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(0, G_levelId)) {
        hasPlayAll = 1;
        PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003AA380, 0x11F9, 0, 1, 1, 0, 0, 0, 0xFFFFFFFF);
        numItems = 1;
    }
    selected = hasPlayAll;

    for (i = 0; i < count; i++) {
        if (!VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(i, G_levelId)
            && !VehicleChallengeGlobal_IsSectionLocked__FUiUi(i, G_levelId)) {
            if (i == 0)
                selected = numItems;
            PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003AA380, firstText + i, i, 0, 1, 0, 0, 0, 0xFFFFFFFF);
            numItems++;
        }
    }

    for (i = 0; i < count; i++) {
        unsigned int played = VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(i, G_levelId);

        if (played && !VehicleChallengeGlobal_IsSectionLocked__FUiUi(i, G_levelId)) {
            if (i == 0)
                selected = numItems;
            PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003AA380, firstText + i, i, 0, 1, played, 0, 4, 0xFFFFFFFF);
            numItems++;
        }
    }

    for (i = 0; i < count; i++) {
        if (VehicleChallengeGlobal_IsSectionLocked__FUiUi(i, G_levelId))
            PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003AA380, firstText + i, i, 0, 0, 0, 0, 0, 0xFFFFFFFF);
    }

    D_L01_003AA380.flags |= 0x10;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003AA380);

    if (hasPlayAll) {
        PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(&D_L01_003AA380, 0, 0, 0xFF0080FF, 0xFF0080FF, 0xFF0080FF, 0);
        PAUSEMENU_SetTextUseSubnodeColor__FP10tPAUSEMENUUiUib(&D_L01_003AA380, 0, 0, 1);
    }

    for (item = 0; item < count; item++) {
        if (VehicleChallengeGlobal_IsSectionLocked__FUiUi(item, G_levelId)) {
            PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(&D_L01_003AA380, item + hasPlayAll, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
            PAUSEMENU_SetTextUseSubnodeColor__FP10tPAUSEMENUUiUib(&D_L01_003AA380, item + hasPlayAll, 0, 1);
        }
    }

    PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(&D_L01_003AA380, selected);
}
