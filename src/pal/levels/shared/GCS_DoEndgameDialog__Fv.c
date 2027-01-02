/* GCS_DoEndgameDialog__Fv -- 396 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Offers the replay menu at the end of the game and starts what the player
 * picked; outside the endgame it simply changes the level.
 */

typedef struct GlobalVars {
    char pad_000[0xEC4];
    int nextLevel;              /* 0xEC4 */
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned char D_L24_0022164C;
extern unsigned char D_L24_0022164D;
extern unsigned char UPDATE_G_RequestAutoSaveNextLevelChange;

extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);
extern int UPDATE_ChangeToLevel__Fib(int level, int now);
extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int kind, char *title, char *first, char *second);
extern int HUDDIAG_GetLastInput__Fv(void);
extern void GLOBALVARS_SetReplay__Fv(void);
extern void GLOBALVARS_SetNextLoadLevel__Fi(int level);
extern void MEMCARDCLIENT_SetOverwriteOnNextAutoSave__Fv(void);
extern void MEMCARDCLIENT_SetMemcardFileType__F17eMEMCARD_FILETYPEb(int type, int flag);
extern void MEMCARDCLIENT_WaitAndSync__Fv(void);
extern int GCS_ReplayOption_QuitWaitAutoSave__Fv(void);
extern void GCS_ReplayOption_QuitAutoSaveDone__Fv(void);
extern void SCRN_NOSCREEN_SetCbs__FPFv_bPFv_vT1(int (*wait)(void), void (*done)(void), int (*other)(void));
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern void PAUSEMODE_ZapNoPauseModeCounter__Fv(void);
extern int PAUSEMODE_SetPauseMode__FUibT1(unsigned int screen, int flag, unsigned int other);

static __inline__ void WaitForSave(int (*wait)(void), void (*done)(void), int (*other)(void))
{
    D_L24_0022164C = 1;
    D_L24_0022164D = 1;
    SCRN_NOSCREEN_SetCbs__FPFv_bPFv_vT1(wait, done, other);
}

void GCS_DoEndgameDialog__Fv(void)
{
    if (!D_L24_0022164D && pGV->nextLevel != 30) {
        UPDATE_ChangeToLevel__Fib(0, 1);
    } else {
        if (GLOBAL_GetFlag__FUiUc(0xD0, 0xFF)) {
            GLOBAL_SetFlag__FUiUcUc(0xD0, 0, 0xFF);
            UPDATE_G_RequestAutoSaveNextLevelChange = 0;
            UPDATE_ChangeToLevel__Fib(0, 1);
        } else {
            char *title = GetStr__Fi(0x784);
            char *first = GetStr__Fi(0x785);
            char *second = GetStr__Fi(0x786);
            int input;

            HUDDIAG_Show__FUiPcN21(4, title, first, second);
            input = HUDDIAG_GetLastInput__Fv();
            if (input == 3) {
                GLOBALVARS_SetReplay__Fv();
                GLOBALVARS_SetNextLoadLevel__Fi(1);
                MEMCARDCLIENT_SetOverwriteOnNextAutoSave__Fv();
                MEMCARDCLIENT_SetMemcardFileType__F17eMEMCARD_FILETYPEb(0, 1);
                MEMCARDCLIENT_WaitAndSync__Fv();
                WaitForSave(GCS_ReplayOption_QuitWaitAutoSave__Fv,
                    GCS_ReplayOption_QuitAutoSaveDone__Fv, 0);
                if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
                    PAUSEMODE_RequestScreen__FUi(40);
                } else {
                    PAUSEMODE_ZapNoPauseModeCounter__Fv();
                    PAUSEMODE_SetPauseMode__FUibT1(40, 0, 0);
                }
            } else if (input == 4) {
                UPDATE_G_RequestAutoSaveNextLevelChange = 0;
                UPDATE_ChangeToLevel__Fib(30, 1);
            }
        }
    }
}
