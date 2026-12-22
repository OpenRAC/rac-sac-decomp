/* func_FE_007920 -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Carries out a requested change of game mode, once the pause menu can be left. The mode
 * to return to is noted when the pause mode is entered, and used when it is left.
 */

typedef struct GameModeState {
    int current;                    /* 0x00 */
    int next;                       /* 0x04 */
} GameModeState;

typedef struct GameModeFlag {
    int value;                      /* 0x00 */
} GameModeFlag;

typedef enum GAME_MODE_LIST {
    MODE_NONE = 0,
    MODE_RESUME = 4,
    MODE_PAUSE = 6,
    MODE_SPACE_PAUSE = 15
} GAME_MODE_LIST;

extern GameModeState g_GameMode;
extern GameModeFlag D_FE_000F04B4;
extern void func_FE_007B10(void);
extern void func_FE_007A20(int mode);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(GAME_MODE_LIST mode);
extern int UPDATE_IsThisModeChangeInQueue__F14GAME_MODE_LIST(GAME_MODE_LIST mode);
extern void UPDATE_GetGameMode__Fv(int *mode);
extern int PAUSEMODE_IsOkToExit__Fv(void);
extern int PAUSEMODE_GetGameModeOnPauseModeEntrance__Fv(void);
extern void PAUSEMODE_SetGameModeOnPauseModeEntrance__F14GAME_MODE_LIST(GAME_MODE_LIST mode);

void func_FE_007920(void)
{
    int next;

    if (g_GameMode.next == 0)
        return;
    if (g_GameMode.next == g_GameMode.current) {
        g_GameMode.next = 0;
        return;
    }
    func_FE_007B10();
    while (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(MODE_PAUSE) && !PAUSEMODE_IsOkToExit__Fv())
        ;
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(MODE_PAUSE)
        && UPDATE_IsThisModeChangeInQueue__F14GAME_MODE_LIST(MODE_RESUME)) {
        g_GameMode.next = PAUSEMODE_GetGameModeOnPauseModeEntrance__Fv();
        PAUSEMODE_SetGameModeOnPauseModeEntrance__F14GAME_MODE_LIST(0);
    } else if (UPDATE_IsThisModeChangeInQueue__F14GAME_MODE_LIST(MODE_PAUSE)
               && !UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(MODE_SPACE_PAUSE)) {
        int mode;

        UPDATE_GetGameMode__Fv(&mode);
        PAUSEMODE_SetGameModeOnPauseModeEntrance__F14GAME_MODE_LIST(mode);
    }
    D_FE_000F04B4.value = 0;
    next = g_GameMode.next;
    g_GameMode.next = 0;
    g_GameMode.current = next;
    func_FE_007A20(next);
}
