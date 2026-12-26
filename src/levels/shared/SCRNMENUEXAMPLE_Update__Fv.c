/* SCRNMENUEXAMPLE_Update__Fv -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the example menu: passes the buttons to its dialog while one is open, leaves on
 * cancel, acts on the chosen item on confirm, and otherwise moves in the menu.
 */

typedef struct tPAUSEMENU_NODE {
    char pad_00[0xCC];
    unsigned char active;           /* 0xCC */
    char pad_CD[3];
    int action;                     /* 0xD0 */
} tPAUSEMENU_NODE;

typedef struct tPAUSEMENU {
    tPAUSEMENU_NODE **items;        /* 0x00 */
    char pad_04[4];
    int selection;                  /* 0x08 */
    char pad_0C[0x10];
    int cursorColor;                /* 0x1C */
} tPAUSEMENU;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;
extern tPAUSEMENU D_L01_0025ED88;
extern char PAUSEMODE_G_CursorCycleFx[];
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int mask);
extern int HUDDIAG_IsShowing__Fv(void);
extern void SCRNMENUEXAMPLE_UpateHudDiag__FUi(unsigned int buttons);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int data);
extern void SCRNMENUEXAMPLE_ShowDialog__Fv(void);
extern int PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *effect);

static __inline__ void Leave(void)
{
    HUDSOUND_Play__F9eHUDSOUND(7);
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
}

void SCRNMENUEXAMPLE_Update__Fv(void)
{
    unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);

    if (HUDDIAG_IsShowing__Fv()) {
        SCRNMENUEXAMPLE_UpateHudDiag__FUi(buttons);
    } else if (buttons & 0x410) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        Leave();
    } else if (buttons & 0x80) {
        if (D_L01_0025ED88.items[D_L01_0025ED88.selection]->active) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            if (D_L01_0025ED88.items[D_L01_0025ED88.selection]->action == 0) {
                Leave();
            } else if (D_L01_0025ED88.items[D_L01_0025ED88.selection]->active) {
                if (D_L01_0025ED88.items[D_L01_0025ED88.selection]->action == 1002)
                    SCRNMENUEXAMPLE_ShowDialog__Fv();
            }
        }
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_0025ED88, buttons);
    }
    D_L01_0025ED88.cursorColor = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(
        (tHUDCYCLEFX *)PAUSEMODE_G_CursorCycleFx);
}
