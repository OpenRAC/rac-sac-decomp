/* SCRNOLDSAV_Update__Fv -- 832 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the screen that looks for an old save of the previous game: answers its
 * dialogs, watches the memory card, unlocks the skins when the save is found
 * and leaves for the pause menu or the game.
 * Step 6 and button 0x10 have the same body, and the result of the last card check is
 * ignored; the retail code holds that body twice and makes that call too.
 */

extern int D_L01_00263694;
extern char D_L01_003A9120[];
extern const char D_L01_002A0200[];

extern int HUDPROMQ_IsShowing__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern int HUDDIAG_IsShowing__Fv(void);
extern int HUDDIAG_GetLastType__Fv(void);
extern unsigned int HUDDIAG_GetLastInput__Fv(void);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void HUDDIAG_Show__FUiPcN21(unsigned int type, char *text, char *accept, char *cancel);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int MEMCARDCLIENT_IsAbortedStatus__Fb(int wait);
extern void MEMCARDCLIENT_ClearAbortedStatus__Fv(void);
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);
extern int MEMCARDCLIENT_IsMemcardInserted__Fb(int wait);
extern void MEMCARDLCIENT_RequestExamineForRcp1SmSave__Fv(void);
extern void SCRNOLDSAV_ShowDialog__Fv(void);
extern void SCRNOLDSAV_ExitScreen__Fv(void);
extern void SCRNSKINSCREEN_UnlockSizeMattersSkins__Fv(void);
extern void FADEOVERLAY_Pause_Refresh__FUiUcUcUcb(unsigned int color, unsigned char fadeIn,
    unsigned char fadeOut, unsigned char frames, int hold);
extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

static __inline__ void SetStep(int step)
{
    D_L01_00263694 = step;
}

void SCRNOLDSAV_Update__Fv(void)
{
    unsigned int pressed;

    if (HUDPROMQ_IsShowing__Fv())
        return;
    pressed = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);

    if (HUDDIAG_IsShowing__Fv() && MEMCARDCLIENT_IsAbortedStatus__Fb(1)) {
        switch (HUDDIAG_GetLastInput__Fv()) {
        case 2:
            HUDDIAG_Terminate__Fb(0);
            MEMCARDCLIENT_ClearAbortedStatus__Fv();
            D_L01_00263694 = 6;
            break;
        case 1:
            HUDDIAG_Terminate__Fb(0);
            MEMCARDCLIENT_ClearAbortedStatus__Fv();
            if (D_L01_00263694 != 0)
                D_L01_00263694 = 1;
            break;
        case 0:
        default:
            SCRNOLDSAV_ShowDialog__Fv();
            break;
        }
    } else if (HUDDIAG_IsShowing__Fv() && HUDDIAG_GetLastType__Fv() != 0) {
        unsigned int input = HUDDIAG_GetLastInput__Fv();

        HUDDIAG_ShowFor__FUi(10);
        switch (D_L01_00263694) {
        case 1:
        case 3:
        case 4:
            if (input == 1) {
                D_L01_00263694 = 2;
                HUDDIAG_Show__FUiPcN21(0, GetStr__Fi(0xB68), 0, 0);
                MEMCARDLCIENT_RequestExamineForRcp1SmSave__Fv();
            } else if (input == 2) {
                SCRNOLDSAV_ExitScreen__Fv();
            }
            break;
        case 2:
            break;
        case 5:
            if (input == 1) {
                SCRNSKINSCREEN_UnlockSizeMattersSkins__Fv();
                SCRNOLDSAV_ExitScreen__Fv();
            }
            break;
        }
    } else {
        HUDDIAG_ShowFor__FUi(10);
        if (MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
            HUDDIAG_Show__FUiPcN21(0, GetStr__Fi(0xB68), 0, 0);
            FADEOVERLAY_Pause_Refresh__FUiUcUcUcb(0xE0000000, 0x20, 0x20, 2, 0);
        } else if (!MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
            HUDDIAG_Show__FUiPcN21(3, GetStr__Fi(0xB63), GetStr__Fi(0xA94), GetStr__Fi(0x71D));
            SetStep(3);
        } else if (D_L01_00263694 == 2) {
            if (MEMCARDCLIENT_IsAbortedStatus__Fb(1)) {
                sprintf(D_L01_003A9120, D_L01_002A0200, GetStr__Fi(0xB5E));
                SCRNOLDSAV_ShowDialog__Fv();
                D_L01_00263694 = 6;
            } else {
                MEMCARDCLIENT_IsMemcardInserted__Fb(0);
            }
        } else if (D_L01_00263694 == 6) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            HUDSOUND_Play__F9eHUDSOUND(7);
            PAUSEMODE_RequestScreen__FUi(0x1B);
        } else if (pressed & 0x400) {
            HUDSOUND_Play__F9eHUDSOUND(7);
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        } else if (pressed & 0x10) {
            HUDSOUND_Play__F9eHUDSOUND(0);
            HUDSOUND_Play__F9eHUDSOUND(7);
            PAUSEMODE_RequestScreen__FUi(0x1B);
        }
    }
}
