/* UPDATE_ChangeToLevel__Fib -- 144 bytes. FE.REL 0x007888 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x70; 2 of 36 words differ.
 * With the gnu-ee-trial-leaf-return-split compiler of
 * OpenRAC/rac5-sm-decomp (tools/compiler/build_gnu_ee.sh
 * gnu-ee-trial-leaf-return-split) and the gnu-ee-20261015 preprocessor and
 * assembler, a route this project has not qualified, it links exactly at
 * all 1 placement.
 * The compiled code loads the constant 7 for the mode argument before the
 * byte store to the global flag, whereas retail does the store first and
 * fills the call's delay slot with the constant load. The store also refers
 * to a named data symbol where retail has no symbol relocation. Mismatch
 * class: instruction scheduling (delay-slot fill) plus a symbol reference
 * difference.
 *
 * Frontend level-change entry: optionally clears a counter in the global
 * variables, resolves a pending weapon level-up, records the next level,
 * and switches the game mode, returning 1.
 *
 * Reopen with the flag byte addressed through the real global-variable
 * structure or a fixed-address pointer rather than an extern symbol, since
 * the symbol reference itself differs from retail and may be what changes
 * the scheduler's choice.
 */
extern char *pGV;
extern char D_FE_000F04B8;

extern int UPDATE_IsWeaponLevelUpEffectQueued__Fv(void);
extern int UPDATE_GadgetToLevelUp__Fv(void);
extern void UPDATE_ResetWeaponLevelup__Fv(void);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int flag, unsigned char value, unsigned char mask);
extern void GLOBALVARS_SetNextLoadLevel__Fi(int level);
extern int UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int level);

int UPDATE_ChangeToLevel__Fib_FE(int level, int clearCounter)
{
    if (clearCounter) {
        *(int *)(pGV + 0xEC4) = 0;
    }
    if ((unsigned int)(level - 1) < 0x1E) {
        if (UPDATE_IsWeaponLevelUpEffectQueued__Fv()) {
            GLOBAL_SetFlag__FUiUcUc(0x48, (unsigned char)UPDATE_GadgetToLevelUp__Fv(), 0xFF);
            UPDATE_ResetWeaponLevelup__Fv();
        }
    }
    GLOBALVARS_SetNextLoadLevel__Fi(level);
    D_FE_000F04B8 = 0;
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(7, level);
    return 1;
}
