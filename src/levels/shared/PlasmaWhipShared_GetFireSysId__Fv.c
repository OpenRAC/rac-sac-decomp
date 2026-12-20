/* PlasmaWhipShared_GetFireSysId__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the entry of a per-level table that the current power level of
 * the plasma whip selects.
 *
 * Adapted from rac5-sm-decomp src/levels/04_metalis/LEVEL_04_14F808.c.
 */

extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int id);
extern int D_L03_002977C0[];

int PlasmaWhipShared_GetFireSysId__Fv(void)
{
    return D_L03_002977C0[GADGET_GetCurrentPowerLevel__FUi(7)];
}
