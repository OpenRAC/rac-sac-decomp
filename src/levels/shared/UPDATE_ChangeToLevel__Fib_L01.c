/* UPDATE_ChangeToLevel__Fib -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a change to another level: optionally records the current level id
 * in the global record, clears the weapon level-up state when a level-up is
 * queued, sets the next load level and switches the game mode.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_01A8A8.c.
 */

extern int G_levelId;
extern char *pGV;
extern char D_L01_0024D628;
extern int UPDATE_IsWeaponLevelUpEffectQueued__Fv(void);
extern unsigned int UPDATE_GadgetToLevelUp__Fv(void);
extern void UPDATE_ResetWeaponLevelup__Fv(void);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);
extern void GLOBALVARS_SetNextLoadLevel__Fi(int level);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

int UPDATE_ChangeToLevel__Fib(int level, int record)
{
    if (record != 0) {
        int v = G_levelId;
        *(int *)(pGV + 0xEC4) = v;
    }
    if ((unsigned int)(level - 1) < 0x1E) {
        if (UPDATE_IsWeaponLevelUpEffectQueued__Fv() != 0) {
            unsigned char gadget = (unsigned char)UPDATE_GadgetToLevelUp__Fv();
            GLOBAL_SetFlag__FUiUcUc(0x48, gadget, 0xFF);
            UPDATE_ResetWeaponLevelup__Fv();
        }
    }
    GLOBALVARS_SetNextLoadLevel__Fi(level);
    D_L01_0024D628 = 0;
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(7, level);
    return 1;
}
