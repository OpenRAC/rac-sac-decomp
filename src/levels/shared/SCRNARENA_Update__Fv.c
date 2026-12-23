/* SCRNARENA_Update__Fv -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles the arena menu's input: button 0x80 switches to game mode 4 when
 * the selected item's index is past the arena entries and only plays a sound
 * otherwise; other buttons go to the menu.
 */

typedef struct PauseMenuItem {
    char pad_00[0xD0];
    unsigned int index;             /* 0xD0 */
} PauseMenuItem;

typedef struct tPAUSEMENU {
    PauseMenuItem **items;          /* 0x00 */
    unsigned int numItems;          /* 0x04 */
    int selection;                  /* 0x08 */
} tPAUSEMENU;

extern tPAUSEMENU D_L01_003AA2C8;
extern unsigned int D_L01_003AA2C0;

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);

void SCRNARENA_Update__Fv(void)
{
    unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    tPAUSEMENU *menu = &D_L01_003AA2C8;

    if (buttons & 0x80) {
        if (menu->items[menu->selection]->index >= D_L01_003AA2C0) {
            HUDSOUND_Play__F9eHUDSOUND(7);
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        } else {
            HUDSOUND_Play__F9eHUDSOUND(6);
        }
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(menu, buttons);
    }
}
