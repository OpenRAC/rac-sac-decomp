/* func_L01_038F50 -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the flag is set, clears cheat 13 if it is currently active.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0AFC30.c.
 */

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern void CHEAT_Deactivate__FUi(unsigned int cheat);

void func_L01_038F50(int flag)
{
    if (flag) {
        if (CHEAT_IsActive__FUi(13))
            CHEAT_Deactivate__FUi(13);
    }
}
