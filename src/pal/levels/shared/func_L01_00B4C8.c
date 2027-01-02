/* func_L01_00B4C8 -- 60 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up the overdamped spring at the module's data block with fixed
 * constants (40.0, 30.0 and 1/25).
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_002530.c.
 */

extern char D_L01_0031A5B0[];
extern void MU_OverdampedSpringSetup__FP11SpringCoefffff(void *p, float a, float b, float c);

void func_L01_00B4C8(void)
{
    MU_OverdampedSpringSetup__FP11SpringCoefffff(D_L01_0031A5B0, 40.0f, 30.0f, 1.0f / 25.0f);
}
