/* SCRNGAMECHEATS_Update__Fv -- 516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the cheats screen: counts the skill points, shows the text
 * of the selected cheat and toggles it or leaves the screen.
 */

typedef struct {
    int field_00;
    int skillPoints; /* 0x04 */
    unsigned int text; /* 0x08 */
    unsigned int cheat; /* 0x0C */
} CheatEntry;

typedef struct {
    char pad_00[8];
    int selection; /* 0x08 */
} tPAUSEMENU;

typedef struct {
    char pad_00[0x4E0];
    unsigned char bits[0x22]; /* 0x4E0 */
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned int g_skillPointsCompleted;
extern int D_L01_00263DEC;
extern tPAUSEMENU D_L01_003A9500;
extern CheatEntry D_L01_002A1350[];

extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern unsigned int CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern void *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern void BACKG_TEXTSTREAMER_RequestLoad__FUiUi(unsigned int slot, unsigned int text);
extern int HUDDIAG_IsShowing__Fv(void);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void CHEAT_Toggle__FUi(unsigned int cheat);
extern void func_L01_0A3A18(void);

void SCRNGAMECHEATS_Update__Fv(void)
{
    unsigned int pressed;
    unsigned int buttons;
    CheatEntry *entry;
    int count;
    int unlocked;
    void *node;
    unsigned int i;

    pressed = CONTROLLER_GetButtonsPressed__FUi(0x16C4);
    buttons = CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(0x16C4);
    if (buttons & 0xC) {
        if (D_L01_00263DEC != 0) {
            buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
            D_L01_00263DEC = D_L01_00263DEC - 1;
        } else {
            D_L01_00263DEC = 4;
        }
    } else {
        D_L01_00263DEC = 4;
    }
    entry = &D_L01_002A1350[D_L01_003A9500.selection];
    count = 0;
    for (i = 0x18; i < 0x22; i++) {
        unsigned char mask;

        for (mask = 1; mask != 0; mask <<= 1) {
            if (pGV->bits[i] & mask) {
                count++;
            }
        }
    }
    g_skillPointsCompleted = count;
    unlocked = count >= entry->skillPoints;
    node = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A9500);
    if (unlocked) {
        BACKG_TEXTSTREAMER_RequestLoad__FUiUi(0, entry->text);
    } else {
        BACKG_TEXTSTREAMER_RequestLoad__FUiUi(0, 14);
    }
    if (!HUDDIAG_IsShowing__Fv()) {
        if (pressed & 0x400) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        } else if (pressed & 0x10) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            if (PAUSEMODE_RequestPreviousPauseScreen__Fv() == 0) {
                UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
            }
        } else if (pressed & 0x80) {
            if (node != 0) {
                if (unlocked) {
                    HUDSOUND_Play__F9eHUDSOUND(11);
                    CHEAT_Toggle__FUi(entry->cheat);
                } else {
                    HUDSOUND_Play__F9eHUDSOUND(12);
                }
            }
        } else {
            PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_003A9500, buttons);
        }
        func_L01_0A3A18();
    }
}
