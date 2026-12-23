/* SCRNARENA_AddItem__FUiUi -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds an entry to the arena menu's list and rebuilds the menu from it.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct ArenaItem {
    unsigned int text;              /* 0x00 */
    unsigned int value;             /* 0x04 */
} ArenaItem;

typedef struct tPAUSEMENU {
    char pad_00[0x14];
    unsigned int flags;             /* 0x14 */
} tPAUSEMENU;

extern ArenaItem D_L01_003AA240[];
extern unsigned int D_L01_003AA2C0;
extern tPAUSEMENU D_L01_003AA2C8;
extern char D_L01_00267338[];

extern int PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPcUiUi(tPAUSEMENU *menu, char *buffer,
                                                               unsigned int size, unsigned int flags);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(tPAUSEMENU *menu, int active, int show);
extern int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(tPAUSEMENU *menu, short left, short top, short right,
                                                        short bottom);
extern int PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, unsigned int a,
                                                                       unsigned int b);
extern char *GetStr__Fi(int id);
extern int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(tPAUSEMENU *menu, unsigned int text, unsigned int index,
                                                          unsigned int a, unsigned int b, unsigned int c, int active,
                                                          unsigned int value, unsigned int color);
extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *menu);

void SCRNARENA_AddItem__FUiUi(unsigned int text, unsigned int value)
{
    HUD_BoundingBox16 box;
    unsigned int i;

    D_L01_003AA240[D_L01_003AA2C0].value = value;
    D_L01_003AA240[D_L01_003AA2C0].text = text;
    D_L01_003AA2C0++;

    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPcUiUi(&D_L01_003AA2C8, D_L01_00267338, 0x1000, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBC, &box, 0.0f);
    PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003AA2C8, 1, 1);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003AA2C8, box.left, box.top, box.right, box.bottom);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003AA2C8, 0xC3, 0xC2);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003AA2C8, 0x40602020, 0xFFB07050);
    for (i = 0; i < D_L01_003AA2C0; i++)
        PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003AA2C8,
                                                       (unsigned int)GetStr__Fi(D_L01_003AA240[i].text), i, 0, 0, 0,
                                                       1, D_L01_003AA240[i].value, 0xFFFFFFFF);
    D_L01_003AA2C8.flags |= 0x14;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003AA2C8);
}
