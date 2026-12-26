/* func_L01_0A6CD8 -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the menu of the cinematics screen with one item for every movie that was
 * unlocked, or for all of them when the switch for that is on.
 * As in the retail code, the lock starts as set and the result of the test is combined with it,
 * which has no effect.
 */

typedef unsigned int uint;

struct tPAUSEMENU {
    char pad_00[0x14];
    uint flags;                         /* 0x14 */
};

struct HUD_BoundingBox16 {
    int left;                           /* 0x00 */
    int top;                            /* 0x04 */
    int right;                          /* 0x08 */
    int bottom;                         /* 0x0C */
};

/* A movie: its title, the level it belongs to and its bit among those of the planet. */
struct CinematicData {
    int text;                           /* 0x00 */
    int level;                          /* 0x04 */
    uint bit;                           /* 0x08 */
    int unk_0C;                         /* 0x0C */
};

extern "C" {
extern unsigned char *D_L01_00265470;
extern CinematicData D_L01_00265478[];
extern tPAUSEMENU D_L01_003A9850;
extern unsigned char G_SCRNCINEMATICS_ShowAllMovies;

int PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(tPAUSEMENU *menu, unsigned char *buffer, uint size,
    uint flags);
int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(uint widget, HUD_BoundingBox16 *box, float time);
int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(tPAUSEMENU *menu, short left, short top, short right, short bottom);
int PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, uint box, uint selectedBox);
int PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, uint top, uint bottom);
int PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(tPAUSEMENU *menu, bool active, bool shown);
int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(tPAUSEMENU *menu, uint text, uint value, uint icon, uint x,
    uint y, bool wrap, uint font, uint color);
int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *menu);
int SCRNCINEMATICS_GetDataIndex__FUi(uint text);
uint GLOBAL_GetFlagBitU16__FUiUc(uint flag, unsigned char bit);
void func_L01_0A6CD8();
}

/* The planet a level belongs to: three levels each, zero for none. */
static inline int GetPlanet(int level)
{
    return level != 0 ? (level - 1) / 3 + 1 : 0;
}

static inline bool IsLocked(int level, uint bit)
{
    return !GLOBAL_GetFlagBitU16__FUiUc(GetPlanet(level) * 2 + 0x7C, bit);
}

void func_L01_0A6CD8()
{
    HUD_BoundingBox16 box;

    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(&D_L01_003A9850, D_L01_00265470, 0x2031C, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xB0, &box, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A9850, box.left, box.top, box.right, box.bottom);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A9850, 0xAF, 0xFFFFFFFF);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A9850, 0x40602020, 0xFFB07050);
    for (int text = 0x1051; text < 0x1082; text++) {
        bool locked = true;

        PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A9850, true, true);
        int index = SCRNCINEMATICS_GetDataIndex__FUi(text);
        if (index >= 0) {
            locked &= IsLocked(D_L01_00265478[index].level, D_L01_00265478[index].bit);
            if (!locked || G_SCRNCINEMATICS_ShowAllMovies)
                PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A9850, text, 0, index, 0, 0, false, 0,
                    0xFFFFFFFF);
        }
    }
    D_L01_003A9850.flags |= 0x14;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A9850);
}
