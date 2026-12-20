/* CHEAT_Reset__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the flag word of each entry in a 64-entry cheat table and
 * sets the second word of each entry to 14.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_02A118.c.
 */

extern int D_L01_0031B1D8[];

void CHEAT_Reset__Fv(void)
{
    int *entry = D_L01_0031B1D8;
    int *end = D_L01_0031B1D8 + 192;
    for (; entry < end; entry += 3) {
        *entry = 0;
        entry[2] = 14;
    }
}
