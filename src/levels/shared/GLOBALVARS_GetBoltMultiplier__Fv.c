/* GLOBALVARS_GetBoltMultiplier__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 outside replay mode, otherwise the bolt-multiplier global flag.
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_028650.c.
 */

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);

int GLOBALVARS_GetBoltMultiplier__Fv(void)
{
    if (GLOBALVARS_IsInReplayMode__Fv() == 0)
        return 1;
    return GLOBAL_GetFlag__FUiUc(0x4D, 0xFF);
}
