/* func_L01_09C898 -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a pause menu with one item for every entry of the current list.
 */

typedef struct tPAUSEMENU {
    char pad_00[0x14];
    unsigned int flags;                 /* 0x14 */
} tPAUSEMENU;

typedef struct HUD_BoundingBox16 {
    int left;                           /* 0x00 */
    int top;                            /* 0x04 */
    int right;                          /* 0x08 */
    int bottom;                         /* 0x0C */
} HUD_BoundingBox16;

typedef struct MenuList {
    char pad_00[4];
    unsigned int *icons;                /* 0x04 */
    unsigned int firstText;             /* 0x08 */
    unsigned int endText;               /* 0x0C */
    unsigned int firstValue;            /* 0x10 */
} MenuList;

extern unsigned char *D_L01_00262830;
extern MenuList *D_L01_00262920;
extern tPAUSEMENU D_L01_003A6790;

extern int PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(tPAUSEMENU *menu,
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
extern int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(
    tPAUSEMENU *menu, unsigned int text, unsigned int value, unsigned int icon, unsigned int x,
    unsigned int y, int wrap, unsigned int font, unsigned int color);
extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *menu);

void func_L01_09C898(void)
{
    HUD_BoundingBox16 box;
    unsigned int count;
    unsigned int i;

    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(&D_L01_003A6790, D_L01_00262830, 0x2031C, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xFA, &box, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A6790, box.left, box.top, box.right,
                                                  box.bottom);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A6790, 0xF9, 0xFFFFFFFF);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A6790, 0x40602020, 0xFFB07050);

    count = D_L01_00262920->endText - D_L01_00262920->firstText;
    for (i = 0; i < count; i++) {
        PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A6790, 1, 1);
        PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A6790, D_L01_00262920->firstText + i,
                                                         D_L01_00262920->firstValue + i,
                                                         D_L01_00262920->icons[i], 0, 0, 0, 0,
                                                         0xFFFFFFFF);
    }
    D_L01_003A6790.flags |= 0x14;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A6790);
}
