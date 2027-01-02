/* SCRNMAINMENU_Update__Fv -- 540 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the main menu: answers its dialog while one is open, leaves on cancel,
 * acts on the chosen item on confirm, and otherwise moves in the menu.
 */

typedef struct tPAUSEMENU_NODE {
    int textId;                     /* 0x00 */
    char pad_04[0xC8];
    unsigned char active;           /* 0xCC */
    unsigned char unk_CD;           /* 0xCD */
    char pad_CE[2];
    int action;                     /* 0xD0 */
    char pad_D4[0x14];
} tPAUSEMENU_NODE;

typedef struct tPAUSEMENU {
    tPAUSEMENU_NODE **items;        /* 0x00 */
    char pad_04[4];
    int selection;                  /* 0x08 */
    char pad_0C[0x10];
    int cursorColor;                /* 0x1C */
} tPAUSEMENU;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

extern tPAUSEMENU D_L01_00262FB0;
extern void (*D_L01_00263054)(void);
extern unsigned char SCRNMAINMENU_sg_SelectedRestart;
extern unsigned char SCRNMAINMENU_G_needsLoadScreenOnExit;
extern char PAUSEMODE_G_CursorCycleFx[];
extern int HUDDIAG_IsShowing__Fv(void);
extern int HUDDIAG_GetLastType__Fv(void);
extern unsigned int HUDDIAG_GetLastInput__Fv(void);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int mask);
extern int PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern int UPDATE_IsThisModeChangeInQueue__F14GAME_MODE_LIST(int mode);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int data);
extern void SCRNMAINMENU_ShowDialog__FUi(unsigned int textId);
extern int PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *effect);

void SCRNMAINMENU_Update__Fv(void)
{
    unsigned int buttons;
    int action;

    if (HUDDIAG_IsShowing__Fv() && HUDDIAG_GetLastType__Fv()) {
        switch (HUDDIAG_GetLastInput__Fv()) {
        case 2:
            HUDDIAG_Terminate__Fb(0);
            HUDSOUND_Play__F9eHUDSOUND(0);
            break;
        case 1:
            HUDSOUND_Play__F9eHUDSOUND(1);
            HUDDIAG_Terminate__Fb(0);
            if (SCRNMAINMENU_sg_SelectedRestart) {
                if (D_L01_00263054 != 0) {
                    D_L01_00263054();
                    D_L01_00263054 = 0;
                }
            }
            break;
        case 0:
            HUDDIAG_ShowFor__FUi(3);
            break;
        }
        return;
    }

    buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    if (buttons & 0x410) {
        if (SCRNMAINMENU_G_needsLoadScreenOnExit) {
            HUDSOUND_Play__F9eHUDSOUND(6);
            PAUSEMODE_RequestScreen__FUi(0x21);
        } else {
            HUDSOUND_Play__F9eHUDSOUND(0);
            HUDSOUND_Play__F9eHUDSOUND(7);
            if (!UPDATE_IsThisModeChangeInQueue__F14GAME_MODE_LIST(8)) {
                UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
            }
        }
    } else if (buttons & 0x80) {
        if (D_L01_00262FB0.items[D_L01_00262FB0.selection]->active) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            action = D_L01_00262FB0.items[D_L01_00262FB0.selection]->action;
            SCRNMAINMENU_sg_SelectedRestart = 0;
            if (action == 0) {
                HUDSOUND_Play__F9eHUDSOUND(7);
                UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
            }
            if (action == 0x1ED2) {
                SCRNMAINMENU_sg_SelectedRestart = 1;
                SCRNMAINMENU_ShowDialog__FUi(0x75F);
            } else {
                HUDSOUND_Play__F9eHUDSOUND(6);
                PAUSEMODE_RequestScreen__FUi(action);
            }
        }
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_00262FB0, buttons);
    }
    D_L01_00262FB0.cursorColor = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(
        (tHUDCYCLEFX *)PAUSEMODE_G_CursorCycleFx);
}
