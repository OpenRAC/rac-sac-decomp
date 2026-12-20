/* CHEAT_Update__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the cheat update routine when cheat 6 is active or the cheat
 * enable flag is set.
 */

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern unsigned char D_L01_00253EAC;
extern void func_L01_038D10(void);

void CHEAT_Update__Fv(void)
{
    if (CHEAT_IsActive__FUi(6) != 0 || D_L01_00253EAC != 0)
        func_L01_038D10();
}
