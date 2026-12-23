/* VehicleEnemy_GetDamageModifier__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the damage multiplier of vehicle enemies: 1.15 in replay mode,
 * otherwise 1.
 */

extern int GLOBALVARS_IsInReplayMode__Fv(void);

float VehicleEnemy_GetDamageModifier__Fv(void)
{
    return GLOBALVARS_IsInReplayMode__Fv() ? 1.15f : 1.0f;
}
