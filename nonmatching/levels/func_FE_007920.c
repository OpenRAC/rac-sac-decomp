/* func_FE_007920 -- 252 bytes. FE.REL 0x007920 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x9C; 7 of 63 words differ.
 * The mismatch is in the tail after the branches. Retail rebuilds the high
 * half of the flag's address in a temporary on every path and keeps the
 * game-mode state's address base in a saved register, while the attempt
 * re-forms the state address in another register at each path and builds
 * the flag address separately at the end. This is a register allocation and
 * scheduling difference in the commit tail.
 *
 * Frontend game-mode commit step. If a mode change is pending it returns
 * early when that mode already equals the current one, clearing the pending
 * value. Otherwise it waits for the pause-exit check, then either takes the
 * pending mode from the pause-mode entrance (resetting that entrance) or
 * stores the current game mode into the pause-mode entrance, clears a flag,
 * commits the pending mode as current, and calls the follow-up routine.
 *
 * Reopen with the flag clear moved inside each branch, or when a matched
 * sibling shows the same commit tail with the flag store placed there. The
 * flag sits in a different high-half page from the mode state, so sharing a
 * base with the state is not a realistic lever, and the current source
 * already has one shared tail.
 */
typedef struct {
    int cur;                 /* 0x00 */
    int pending;             /* 0x04 */
} GameModeState;

extern GameModeState g_GameMode;
extern int D_FE_000F04B4;

extern void func_FE_007B10(void);
extern void func_FE_007A20(int mode);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern int UPDATE_IsThisModeChangeInQueue__F14GAME_MODE_LIST(int mode);
extern void UPDATE_GetGameMode__Fv(int *out);
extern int PAUSEMODE_IsOkToExit__Fv(void);
extern int PAUSEMODE_GetGameModeOnPauseModeEntrance__Fv(void);
extern void PAUSEMODE_SetGameModeOnPauseModeEntrance__F14GAME_MODE_LIST(int mode);

void func_FE_007920(void)
{
    int mode;
    int next;

    if (g_GameMode.pending == 0)
        return;
    if (g_GameMode.pending == g_GameMode.cur) {
        g_GameMode.pending = 0;
        return;
    }
    func_FE_007B10();
    while (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6) && PAUSEMODE_IsOkToExit__Fv() == 0)
        ;
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6) && UPDATE_IsThisModeChangeInQueue__F14GAME_MODE_LIST(4)) {
        g_GameMode.pending = PAUSEMODE_GetGameModeOnPauseModeEntrance__Fv();
        PAUSEMODE_SetGameModeOnPauseModeEntrance__F14GAME_MODE_LIST(0);
    } else if (UPDATE_IsThisModeChangeInQueue__F14GAME_MODE_LIST(6)
               && !UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(15)) {
        UPDATE_GetGameMode__Fv(&mode);
        PAUSEMODE_SetGameModeOnPauseModeEntrance__F14GAME_MODE_LIST(mode);
    }
    D_FE_000F04B4 = 0;
    next = g_GameMode.pending;
    g_GameMode.pending = 0;
    g_GameMode.cur = next;
    func_FE_007A20(next);
}
