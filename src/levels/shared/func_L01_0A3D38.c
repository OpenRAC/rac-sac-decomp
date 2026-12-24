/* func_L01_0A3D38 -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Colours the menu of the skin screen: orange for the skin in use, white for the
 * skins already seen and grey for the others. The retail code itself has two
 * separate branches that set the same orange colours.
 */

typedef struct tPAUSEMENU {
    char pad_00[4];
    unsigned int numItems;          /* 0x04 */
    char pad_08[0xC];
    unsigned int flags;             /* 0x14 */
} tPAUSEMENU;

/* Saved record of one playable character. */
typedef struct PlayerRecord {
    signed char skin;               /* 0x00 */
    char pad_01[3];
    int unk_04[12];                 /* 0x04 */
} PlayerRecord;

typedef struct GlobalVars {
    char pad_00000[0x19900];
    PlayerRecord players[4];        /* 0x19900 */
    char pad_199D0[4];
    unsigned int seenSkins;         /* 0x199D4 */
} GlobalVars;

extern GlobalVars *pGV;

typedef struct PauseMenuItem {
    char pad_00[0xD0];
    int value;                      /* 0xD0 */
} PauseMenuItem;

extern tPAUSEMENU D_L01_003A95D8;
extern int D_L01_00264FD0;

extern PauseMenuItem *PAUSEMENU_GetItemNode__FP10tPAUSEMENUUi(tPAUSEMENU *menu,
                                                              unsigned int index);
extern int SCRNSKINSCREEN_CurrentPlayerType__Fv(void);
extern int PAUSEMENU_SetTextItemColor__FP10tPAUSEMENUUiUiUiUiUi(
    tPAUSEMENU *menu, unsigned int index, unsigned int color, unsigned int selectedColor,
    unsigned int disabledColor, unsigned int slot);

static __inline__ int HasFlag(unsigned int flag, unsigned int mask)
{
    return (mask & flag) != 0;
}

void func_L01_0A3D38(void)
{
    unsigned int i;

    for (i = 0; i < D_L01_003A95D8.numItems; i++) {
        PauseMenuItem *item = PAUSEMENU_GetItemNode__FP10tPAUSEMENUUi(&D_L01_003A95D8, i);

        if (item != 0) {
            if (HasFlag(1 << item->value, pGV->seenSkins)) {
                int type = SCRNSKINSCREEN_CurrentPlayerType__Fv();

                if (D_L01_00264FD0 == item->value)
                    PAUSEMENU_SetTextItemColor__FP10tPAUSEMENUUiUiUiUiUi(
                        &D_L01_003A95D8, i, 0xFF0080FF, 0xFF0080FF, 0xFF808080, 0);
                else if (type == 3 && pGV->players[2].skin == item->value)
                    PAUSEMENU_SetTextItemColor__FP10tPAUSEMENUUiUiUiUiUi(
                        &D_L01_003A95D8, i, 0xFF0080FF, 0xFF0080FF, 0xFF808080, 0);
                else
                    PAUSEMENU_SetTextItemColor__FP10tPAUSEMENUUiUiUiUiUi(
                        &D_L01_003A95D8, i, 0xFFFFFFFF, 0xFFFFFFFF, 0xFF808080, 0);
            } else {
                PAUSEMENU_SetTextItemColor__FP10tPAUSEMENUUiUiUiUiUi(
                    &D_L01_003A95D8, i, 0xFF808080, 0xFF808080, 0xFF808080, 0);
            }
        }
    }
}
