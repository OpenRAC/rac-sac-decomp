/* SCRNCHALLMENU_Update__Fv -- 412 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Polls the controller for the challenge menu: a diagnostic overlay takes
 * over input while shown; otherwise one press cancels back to the main
 * mode, another activates the current item (showing a dialog for the two
 * special kinds or requesting the item's screen), and anything else is
 * passed to the generic menu update. Finally stores the cursor cycle color.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C0C28.c.
 */

typedef struct Item {
    char pad_00[0xCC];
    unsigned char enabled_CC;
    char pad_CD[3];
    int kind_D0;
} Item;

typedef struct Menu {
    Item **items_00;
    char pad_04[4];
    int cur_08;
    char pad_0C[0x10];
    int result_1C;
} Menu;

extern Menu D_L01_0025E2F8;
extern char D_L01_0025DAA4;
extern char PAUSEMODE_G_CursorCycleFx[];

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int index);
extern int HUDDIAG_IsShowing__Fv(void);
extern void SCRNCHALLMENU_UpateHudDiag__FUi(unsigned int buttons);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void SCRNCHALLMENU_ShowDialog__FUi(unsigned int id);
extern void SCRNOPTIONS_OptionsSetReturnTo__FUi(unsigned int screen);
extern void SCRNSPECIALMENU_SetPreviousMenu__FUi(unsigned int screen);
extern void SCRNHELPMENU_ReturnScreen__F18ePAUSEMODE_SCREENS(unsigned int screen);
extern void SCRNMAP_SetReturnScreen__F18ePAUSEMODE_SCREENS(unsigned int screen);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(Menu *menu, unsigned int buttons);
extern int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(void *fx);

void SCRNCHALLMENU_Update__Fv(void)
{
    unsigned int flags;
    int k;
    Item *it;
    Menu *m;

    m = &D_L01_0025E2F8;
    flags = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    if (HUDDIAG_IsShowing__Fv()) {
        SCRNCHALLMENU_UpateHudDiag__FUi(flags);
    } else if (flags & 0x410) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    } else if (flags & 0x80) {
        if (m->items_00[m->cur_08]->enabled_CC) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            if (m->items_00[m->cur_08]->kind_D0 == 0) {
                HUDSOUND_Play__F9eHUDSOUND(7);
                UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
            } else {
                HUDSOUND_Play__F9eHUDSOUND(6);
                it = m->items_00[m->cur_08];
                if (it->enabled_CC) {
                    k = it->kind_D0;
                    if (k == 0x64) {
                        D_L01_0025DAA4 = 1;
                        SCRNCHALLMENU_ShowDialog__FUi(0x75F);
                    } else if (k == 0x65) {
                        D_L01_0025DAA4 = 0;
                        SCRNCHALLMENU_ShowDialog__FUi(0x760);
                    } else {
                        SCRNOPTIONS_OptionsSetReturnTo__FUi(0xF);
                        SCRNSPECIALMENU_SetPreviousMenu__FUi(0xF);
                        SCRNHELPMENU_ReturnScreen__F18ePAUSEMODE_SCREENS(0xF);
                        SCRNMAP_SetReturnScreen__F18ePAUSEMODE_SCREENS(0xF);
                        HUDSOUND_Play__F9eHUDSOUND(6);
                        PAUSEMODE_RequestScreen__FUi(k);
                    }
                }
            }
        }
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(m, flags);
    }
    m->result_1C = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFx);
}
