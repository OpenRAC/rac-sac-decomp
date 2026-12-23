/* UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Goes to the given level when it is beyond the highest one reached so far;
 * otherwise ends the level and opens the galactic map screen.
 */

extern unsigned int GLOBALVARS_GetHighestLevelCanGoTo__Fv(void);
extern void SCRNGALACTICMAP_SetLevelEnder__Fv(void);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void PAUSEMODE_RequestScreenWithNoPreviousScreenTracking__FUi(unsigned int screen);
extern unsigned int PAUSEMODE_SetPauseMode__FUibT1(unsigned int screen, int a1, int a2);
extern int UPDATE_ChangeToLevel__Fib(int level, int record);

void UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(int level)
{
    if (GLOBALVARS_GetHighestLevelCanGoTo__Fv() >= level) {
        SCRNGALACTICMAP_SetLevelEnder__Fv();
        if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
            PAUSEMODE_RequestScreenWithNoPreviousScreenTracking__FUi(14);
        } else {
            PAUSEMODE_SetPauseMode__FUibT1(14, 0, 1);
        }
    } else {
        UPDATE_ChangeToLevel__Fib(level, 1);
    }
}
