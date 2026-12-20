/* PlasmaWhipShared_GetMobyFlameEffect__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the flame effect entry for the current plasma whip power level.
 */

extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int index);
extern int D_L03_00297AF8[];

int PlasmaWhipShared_GetMobyFlameEffect__Fv(void)
{
    return D_L03_00297AF8[GADGET_GetCurrentPowerLevel__FUi(7)];
}
