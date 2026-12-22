/* func_L01_09D018 -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the help menu with the messages already shown to the player, the most recent
 * first.
 */

typedef struct tPAUSEMENU {
    char pad_00[0x14];
    unsigned int flags;             /* 0x14 */
} tPAUSEMENU;

typedef struct GlobalVars {
    char pad_000[0xEE0];
    int helpViewCount;              /* 0xEE0 */
} GlobalVars;

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

extern tPAUSEMENU D_L01_003A6890;
extern unsigned char *D_L01_00262928;
extern GlobalVars *pGV;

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

extern int HUDHELP_WasShownAndLogged__Fib(int message, int logged);
extern int HUDHELP_GetHelpViewOrder__Fi(int message);

extern int PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(tPAUSEMENU *menu, int active,
                                                                      int shown);

extern char *GetStr__Fi(int id);

extern int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(
    tPAUSEMENU *menu, char *text, int value, unsigned int icon, unsigned int x, unsigned int y,
    int wrap, unsigned int font, unsigned int color);

extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *menu);

void func_L01_09D018(void)
{
    HUD_BoundingBox16 box;
    int order;

    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(&D_L01_003A6890, D_L01_00262928, 0x2031C, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xFA, &box, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A6890, box.left, box.top, box.right,
                                                  box.bottom);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A6890, 0xF9, 0xFFFFFFFF);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A6890, 0x40602020, 0xFFB07050);

    for (order = pGV->helpViewCount; order != 0; order--) {
        int message;

        for (message = 227; message >= 2; message--) {
            if (HUDHELP_WasShownAndLogged__Fib(-message, 1)
                && HUDHELP_GetHelpViewOrder__Fi(-message) == order) {
                PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A6890, 1, 1);
                PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A6890,
                                                                 GetStr__Fi(message + 1999),
                                                                 -message, 0, 0, 0, 1, 0,
                                                                 0xFFFFFFFF);
                break;
            }
        }
    }
    D_L01_003A6890.flags |= 0x14;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A6890);
}
