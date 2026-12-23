/* VehicleEnemy_GetPauseTimeModifier__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the pause time multiplier of vehicle enemies: 0.85 in replay mode,
 * otherwise 1.
 */

extern int GLOBALVARS_IsInReplayMode__Fv(void);

float VehicleEnemy_GetPauseTimeModifier__Fv(void)
{
    return GLOBALVARS_IsInReplayMode__Fv() ? 0.85f : 1.0f;
}
