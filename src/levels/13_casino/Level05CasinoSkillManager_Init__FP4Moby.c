/* Level05CasinoSkillManager_Init__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts tracking the casino's skill point unless it has already been earned.
 */

extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern unsigned char g_skillPointTempData[];

int Level05CasinoSkillManager_Init__FP4Moby(void *moby)
{
    if (!GLOBAL_GetFlagBit__FUiUc(27, 1)) {
        g_skillPointTempData[12] = 1;
        g_skillPointTempData[8] = 0;
    }
    return 1;
}
