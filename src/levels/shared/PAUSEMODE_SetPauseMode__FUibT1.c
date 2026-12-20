/* PAUSEMODE_SetPauseMode__FUibT1 -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Requests a pause-mode change. Refused while the pause mode itself is
 * active or, unless the second flag is set, while a mode change is queued.
 * When the global gate is clear or the requested mode is 5, the control
 * context is reset, the game mode is switched and the first flag is stored.
 * Returns 1 when the change was applied.
 */

extern int D_FE_000FB704;
extern unsigned char D_FE_001448F8;
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern int UPDATE_IsAModeChangeInQueue__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int game, unsigned int mode);
extern void PAUSEMODE_ChangeControlContextHackery__FUi(unsigned int mode);

int PAUSEMODE_SetPauseMode__FUibT1(unsigned int mode, int flagA, int flagB)
{
    int ret;

    ret = 0;
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        return 0;
    }
    if (!flagB) {
        if (UPDATE_IsAModeChangeInQueue__Fv()) {
            return 0;
        }
    }
    if (D_FE_000FB704 == 0 || mode == 5) {
        PAUSEMODE_ChangeControlContextHackery__FUi(mode);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(6, mode);
        D_FE_001448F8 = flagA;
        ret = 1;
    }
    return ret;
}
