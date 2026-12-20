/* EnemyController_RecomputeRangedAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvars -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the position of the enemy's current target and passes it to the
 * ranged-attack angle recomputation for this controller.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_023F40.c.
 */

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, void *pos);
extern void EnemyController_RecomputeRangedAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4(
    char *self, char *pvars, void *pos);

void EnemyController_RecomputeRangedAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvars(
    char *self, char *pvars)
{
    float pos[4];

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(*(unsigned int *)(self + 0x18C), pos);
    EnemyController_RecomputeRangedAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4(
        self, pvars, pos);
}
