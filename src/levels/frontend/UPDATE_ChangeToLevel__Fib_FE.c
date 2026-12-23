/* UPDATE_ChangeToLevel__Fib -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a change to another level: optionally clears the recorded level id in
 * the global record, stores a queued weapon level-up, sets the next load level
 * and switches the game mode.
 */

typedef struct GlobalVars {
    char pad_00[0xEC4];
    int previousLevel; /* 0xEC4 */
} GlobalVars;

extern GlobalVars *pGV;
extern char D_FE_000F04B8;
extern int UPDATE_IsWeaponLevelUpEffectQueued__Fv(void);
extern unsigned int UPDATE_GadgetToLevelUp__Fv(void);
extern void UPDATE_ResetWeaponLevelup__Fv(void);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);
extern void GLOBALVARS_SetNextLoadLevel__Fi(int level);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

int UPDATE_ChangeToLevel__Fib(int level, int record)
{
    if (record != 0) {
        pGV->previousLevel = 0;
    }
    if (level >= 1 && level <= 30) {
        if (UPDATE_IsWeaponLevelUpEffectQueued__Fv() != 0) {
            GLOBAL_SetFlag__FUiUcUc(0x48, UPDATE_GadgetToLevelUp__Fv(), 0xFF);
            UPDATE_ResetWeaponLevelup__Fv();
        }
    }
    GLOBALVARS_SetNextLoadLevel__Fi(level);
    D_FE_000F04B8 = 0;
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(7, level);
    return 1;
}
