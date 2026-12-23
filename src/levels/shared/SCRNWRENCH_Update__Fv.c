/* SCRNWRENCH_Update__Fv -- 536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles the wrench screen's buttons: leaving the screen, choosing an owned
 * wrench and moving the cursor over the owned ones.
 */

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

struct WrenchScreen {
    char pad_00[0x54];
    int cursor;             /* 0x54 */
    int power;              /* 0x58 */
    char pad_5C[0xD4];
    tHUDCYCLEFX *cursorFx;  /* 0x130 */
};

struct WrenchPowerEntry {
    char pad_00[0xC];
    unsigned int gadget;    /* 0x0C */
};

extern struct WrenchScreen D_L01_003A9B80;
extern struct WrenchPowerEntry D_L01_002670B0[];

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void HUDFXCYCLE_Reset__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void HUDFXCYCLE_Update__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void SCRNWRENCH_UpdateMoby__FUi(unsigned int index);

void SCRNWRENCH_Update__Fv(void)
{
    unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);

    if (buttons & 0x400) {
        HUDSOUND_Play__F9eHUDSOUND(7);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    } else if (buttons & 0x10) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        PAUSEMODE_RequestPreviousPauseScreen__Fv();
    } else if (!(buttons & 0x40)) {
        if (!(buttons & 0x20)) {
            if (buttons & 0x80) {
                unsigned int gadget = D_L01_002670B0[D_L01_003A9B80.cursor].gadget;

                if (gadget == 1 || GADGET_PlayerHasGadget__FUi(gadget)) {
                    HUDSOUND_Play__F9eHUDSOUND(1);
                    HUDFXCYCLE_Reset__FP11tHUDCYCLEFX(D_L01_003A9B80.cursorFx);
                    D_L01_003A9B80.power = D_L01_003A9B80.cursor;
                } else {
                    HUDSOUND_Play__F9eHUDSOUND(12);
                }
            }
        }
    }

    if (buttons & 4) {
        HUDSOUND_Play__F9eHUDSOUND(8);
    } else if (buttons & 8) {
        HUDSOUND_Play__F9eHUDSOUND(8);
        HUDFXCYCLE_Reset__FP11tHUDCYCLEFX(D_L01_003A9B80.cursorFx);
    } else if (buttons & 1) {
        HUDSOUND_Play__F9eHUDSOUND(8);
        do {
            D_L01_003A9B80.cursor--;
            if (D_L01_003A9B80.cursor < 0)
                D_L01_003A9B80.cursor = 4;
        } while (!GADGET_PlayerHasGadget__FUi(D_L01_002670B0[D_L01_003A9B80.cursor].gadget));
    } else if (buttons & 2) {
        HUDSOUND_Play__F9eHUDSOUND(8);
        do {
            D_L01_003A9B80.cursor++;
            if (D_L01_003A9B80.cursor >= 5)
                D_L01_003A9B80.cursor = 0;
        } while (!GADGET_PlayerHasGadget__FUi(D_L01_002670B0[D_L01_003A9B80.cursor].gadget));
    }

    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(D_L01_003A9B80.cursorFx);
    SCRNWRENCH_UpdateMoby__FUi(0);
}
