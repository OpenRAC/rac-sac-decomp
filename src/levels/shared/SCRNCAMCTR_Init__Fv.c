/* SCRNCAMCTR_Init__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears two camera-control flags, then runs a helper for each of six slots.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_118608.c.
 */

extern void func_L01_099020(int slot);
extern char D_L01_0025D466;
extern int D_L01_0025D468;

void SCRNCAMCTR_Init__Fv(void)
{
    unsigned int i;

    D_L01_0025D466 = 0;
    D_L01_0025D468 = 0;
    for (i = 0; i < 6; i++) {
        func_L01_099020((int) i);
    }
}
