/* MobyUtil_GetEnemyAttackDelayCoefficient__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the enemy attack delay coefficient for the current difficulty.
 */

extern float D_L01_00293D20[];
extern int LEVEL_GetDifficulty__Fv(void);

float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void) {
    return D_L01_00293D20[LEVEL_GetDifficulty__Fv()];
}
