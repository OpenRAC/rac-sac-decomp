/* FinalBossFightController_UpdateWon__FP4Moby -- 348 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ends the game after the final boss: completes the level and changes to the next
 * one, or in hardcore mode restores the save and asks whether to save the game.
 */

typedef struct ControllerState {
    char pad_00[0x62];
    unsigned char finished;         /* 0x62 */
} ControllerState;

typedef struct Moby {
    char pad_00[0x58];
    ControllerState *state;         /* 0x58 */
} Moby;

extern int D_L30_0025D10C;
extern unsigned char UPDATE_G_RequestAutoSaveNextLevelChange;
extern unsigned char G_listSaveFromHardcorePrompt;
extern void PAUSEMODE_RefreshNoPauseMode__FUi(unsigned int mode);
extern void PAUSEMODE_ZapNoPauseModeCounter__Fv(void);
extern int PAUSEMODE_SetPauseMode__FUibT1(unsigned int mode, int a, int b);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void LEVEL_OnSuccessfulCompletion__Fv(void);
extern void LEVEL_AwardUncollectedBolts__Fv(void);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int index, unsigned char value, unsigned char mask);
extern int UPDATE_ChangeToLevel__Fib(int level, int flag);
extern void MEMCARDCLIENT_RestoreFromSaveBuffer__Fv(void);
extern int MEMCARDCLIENT_DisableAutoSave__Fv(void);
extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int type, char *title, char *text, char *extra);
extern int HUDDIAG_GetLastInput__Fv(void);

void FinalBossFightController_UpdateWon__FP4Moby(Moby *self)
{
    ControllerState *state = self->state;

    PAUSEMODE_RefreshNoPauseMode__FUi(4);
    switch (D_L30_0025D10C) {
    case 0:
        if (state->finished) {
            MOBY_SetEnemyCanUpdate__Fb(0);
            LEVEL_OnSuccessfulCompletion__Fv();
            LEVEL_AwardUncollectedBolts__Fv();
            if (GLOBAL_GetFlag__FUiUc(0x4A, 0xFF)) {
                D_L30_0025D10C = 1;
            } else {
                UPDATE_G_RequestAutoSaveNextLevelChange = 0;
                UPDATE_ChangeToLevel__Fib(0x20, 1);
            }
        }
        break;
    case 1:
        MEMCARDCLIENT_RestoreFromSaveBuffer__Fv();
        GLOBAL_SetFlag__FUiUcUc(0x4A, 0, 0xFF);
        GLOBAL_SetFlag__FUiUcUc(0x7C, 1, 0xFF);
        MEMCARDCLIENT_DisableAutoSave__Fv();
        D_L30_0025D10C = 2;
        break;
    case 2: {
        char *title = GetStr__Fi(0x789);

        HUDDIAG_Show__FUiPcN21(1, title, GetStr__Fi(0x71F), 0);
        if (HUDDIAG_GetLastInput__Fv() == 1) {
            G_listSaveFromHardcorePrompt = 1;
            PAUSEMODE_ZapNoPauseModeCounter__Fv();
            PAUSEMODE_SetPauseMode__FUibT1(5, 0, 0);
        }
        break;
    }
    }
}
