/* MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the enemy projectile speed coefficient for the current difficulty.
 *
 * Adapted from rac5-sm-decomp src/levels/04_metalis/LEVEL_04_14F808.c.
 */
extern int LEVEL_GetDifficulty__Fv(void);
extern float D_L01_00293D10[];

float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void)
{
    return D_L01_00293D10[LEVEL_GetDifficulty__Fv()];
}
