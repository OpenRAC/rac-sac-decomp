/* SCRNMAINMENUSIMPLE_Update__Fv -- 328 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the simple main menu: passes the buttons to its dialog while one is open,
 * leaves on cancel, acts on the chosen item on confirm, and otherwise moves in the
 * menu.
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

extern tPAUSEMENU D_L01_0025E840;
extern char PAUSEMODE_G_CursorCycleFx[];
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int mask);
extern int HUDDIAG_IsShowing__Fv(void);
extern void SCRNMAINMENUSIMPLE_UpateHudDiag__FUi(unsigned int buttons);
extern void SCRNMAINMENUSIMPLE_ShowDialog__FUi(unsigned int textId);
extern void SCRNOPTIONS_OptionsSetReturnTo__FUi(unsigned int screen);
extern void SCRNSPECIALMENU_SetPreviousMenu__FUi(unsigned int screen);
extern void SCRNMAP_SetReturnScreen__F18ePAUSEMODE_SCREENS(unsigned int screen);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int data);
extern int PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *effect);

static __inline__ void Leave(void)
{
    HUDSOUND_Play__F9eHUDSOUND(0);
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
}

void SCRNMAINMENUSIMPLE_Update__Fv(void)
{
    unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);

    if (HUDDIAG_IsShowing__Fv()) {
        SCRNMAINMENUSIMPLE_UpateHudDiag__FUi(buttons);
    } else if (buttons & 0x400) {
        Leave();
    } else if (buttons & 0x80) {
        tPAUSEMENU_NODE *item = D_L01_0025E840.items[D_L01_0025E840.selection];

        if (item->active) {
            int action = item->action;

            switch (action) {
            case 0x2B:
                SCRNMAINMENUSIMPLE_ShowDialog__FUi(0x75F);
                break;
            case 0x2C:
                SCRNMAINMENUSIMPLE_ShowDialog__FUi(0x760);
                break;
            default:
                SCRNOPTIONS_OptionsSetReturnTo__FUi(0x27);
                SCRNSPECIALMENU_SetPreviousMenu__FUi(0x27);
                SCRNMAP_SetReturnScreen__F18ePAUSEMODE_SCREENS(0x27);
                HUDSOUND_Play__F9eHUDSOUND(6);
                PAUSEMODE_RequestScreen__FUi(action);
                break;
            }
        }
    } else if (buttons & 0x10) {
        Leave();
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_0025E840, buttons);
    }
    D_L01_0025E840.cursorColor = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(
        (tHUDCYCLEFX *)PAUSEMODE_G_CursorCycleFx);
}
