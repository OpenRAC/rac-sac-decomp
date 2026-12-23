/* func_L01_09DC50 -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a pause menu with the sorted missions of all levels.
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

typedef struct tMISSION {
    char pad_00[4];
    unsigned int text;                  /* 0x04 */
    unsigned int value;                 /* 0x08 */
    int state;                          /* 0x0C */
} tMISSION;

extern unsigned char *D_L01_0026305C;
extern tMISSION *pMissionBuffer[0x800];
extern tPAUSEMENU D_L01_003A6990;

extern unsigned int MISSION_GetSortedMissionListMemoryRequired__FiUib(int level, unsigned int flags,
                                                                      int all);
extern void MISSION_UpdateMissionStates__Fv(void);
extern int MISSION_GetSortedMissionList__FPP8tMISSIONiUib(tMISSION **list, int level,
                                                          unsigned int flags, int all);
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

void func_L01_09DC50(void)
{
    HUD_BoundingBox16 box;
    unsigned int count = 0;
    unsigned int i;

    if (MISSION_GetSortedMissionListMemoryRequired__FiUib(-1, 5, 0) < sizeof(pMissionBuffer)) {
        MISSION_UpdateMissionStates__Fv();
        count = MISSION_GetSortedMissionList__FPP8tMISSIONiUib(pMissionBuffer, -1, 5, 0);
    }
    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(&D_L01_003A6990, D_L01_0026305C, 0x2031C, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1AA, &box, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A6990, box.left, box.top, box.right,
                                                  box.bottom);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A6990, 0x1B1, 0x1AF);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A6990, 0x40602020, 0xFFB07050);

    for (i = 0; i < count; i++) {
        PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A6990, 1, 1);
        PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A6990, pMissionBuffer[i]->text,
                                                         pMissionBuffer[i]->value, i, 0, 0, 0,
                                                         pMissionBuffer[i]->state == 3 ? 4 : 0,
                                                         0xFFFFFFFF);
    }
    D_L01_003A6990.flags |= 0x14;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A6990);
}
