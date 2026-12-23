/* func_L01_0A3BC8 -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the menu of the skin screen with the skins that are unlocked.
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

typedef struct SkinInfo {
    int id;                         /* 0x00 */
    unsigned int icon;              /* 0x04 */
    unsigned int text;              /* 0x08 */
} SkinInfo;

typedef struct SkinList {
    SkinInfo *skins;                /* 0x00 */
    unsigned int count;             /* 0x04 */
} SkinList;

extern tPAUSEMENU D_L01_003A95D8;
extern char D_L01_00263DF8[];
extern SkinList *D_L01_00264FD8;

extern int PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPcUiUi(tPAUSEMENU *menu,
                                                                char *buffer,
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
extern int IsSkinUnlocked__F12SPHeroSkinId(int skin);

void func_L01_0A3BC8(void)
{
    HUD_BoundingBox16 box;
    unsigned int i;

    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPcUiUi(&D_L01_003A95D8, D_L01_00263DF8, 0x1000, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1DE, &box, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A95D8, box.left, box.top, box.right,
                                                  box.bottom);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A95D8, 0x1DD, 0xFFFFFFFF);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A95D8, 0x40602020,
                                                                  0xFFB07050);

    for (i = 0; i < D_L01_00264FD8->count; i++) {
        SkinInfo *skin = &D_L01_00264FD8->skins[i];

        if (IsSkinUnlocked__F12SPHeroSkinId(skin->id)) {
            PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A95D8, 1, 1);
            PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A95D8, skin->text, skin->id,
                                                             skin->icon, 0, 0, 0, 0, 0xFFFFFFFF);
        }
    }
    D_L01_003A95D8.flags |= 0x14;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A95D8);
}
