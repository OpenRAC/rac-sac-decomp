/* func_L01_0A66E0 -- 468 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fills the menu of skill points: those already won with their picture, the others with a
 * placeholder until their level has been seen.
 *
 * Adapted from rac-sac-decomp src/levels/shared/func_L01_09D018.c.
 */

typedef struct tPAUSEMENU {
    char pad_00[4];
    unsigned int numItems;          /* 0x04 */
    char pad_08[0xC];
    unsigned int flags;             /* 0x14 */
} tPAUSEMENU;

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct SkillPointInfo {
    int flag;                       /* 0x00 */
    unsigned short text;            /* 0x04 */
    unsigned short icon;            /* 0x06 */
    unsigned int y;                 /* 0x08 */
    unsigned short x;               /* 0x0C */
    unsigned char level;            /* 0x0E */
} SkillPointInfo;

extern tPAUSEMENU D_L01_003A9750;
extern unsigned char *D_L01_00265460;
extern unsigned char D_L01_0026546C;
extern SkillPointInfo SCRNSKILLPOINT_info[];

extern void PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(tPAUSEMENU *menu,
                                                                 unsigned char *buffer,
                                                                 unsigned int size,
                                                                 unsigned int flags);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget,
                                                        HUD_BoundingBox16 *box, float time);
extern int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(tPAUSEMENU *menu, short left, short top,
                                                         short right, short bottom);
extern int PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, unsigned int box,
                                                         unsigned int selectedBox);
extern int PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu,
                                                                         unsigned int top,
                                                                         unsigned int bottom);
extern int PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(tPAUSEMENU *menu, int active,
                                                                      int shown);
extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(
    tPAUSEMENU *menu, unsigned int text, unsigned int value, unsigned int icon, unsigned int x,
    unsigned int y, int wrap, unsigned int font, unsigned int color);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern unsigned int GetStr__Fi(int id);
extern int GLOBALVARS_HasLevelBeenSeen__FUi(unsigned int level);
extern void func_L01_0A68B8(void);

void func_L01_0A66E0(void)
{
    HUD_BoundingBox16 box;
    unsigned int i;

    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(&D_L01_003A9750, D_L01_00265460, 0x2031C, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1D4, &box, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A9750, box.left, box.top, box.right,
                                                  box.bottom);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A9750, 0x1D2, 0xFFFFFFFF);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A9750, 0x40602020,
                                                                  0xFFB07050);

    for (i = 0; i < 65; i++) {
        SkillPointInfo *info = &SCRNSKILLPOINT_info[i];

        int flag = info->flag;

        if (GLOBAL_GetFlagBit__FUiUc((flag >> 3) + 24, flag & 7) || D_L01_0026546C) {
            PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A9750, 1, 1);
            PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(
                &D_L01_003A9750, GetStr__Fi(info->text), 0, info->icon, info->x, info->y, 1, 0,
                0xFFFFFFFF);
        } else {
            unsigned int x = 1989;

            if (GLOBALVARS_HasLevelBeenSeen__FUi(info->level))
                x = info->x;
            PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A9750, 1, 1);
            PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(
                &D_L01_003A9750, GetStr__Fi(info->text), 0, 1989, x, 0, 1, 0, 0xFFFFFFFF);
        }
    }
    D_L01_003A9750.flags |= 0x14;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A9750);
    func_L01_0A68B8();
}
