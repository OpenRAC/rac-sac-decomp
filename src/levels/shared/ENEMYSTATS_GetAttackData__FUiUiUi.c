/* ENEMYSTATS_GetAttackData__FUiUiUi -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the enemy record for the first and third arguments, then
 * returns its attack entry for the second argument.
 *
 * Adapted from rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_0EEFF8.c.
 */

extern void *ENEMYSTATS_GetEnemy__FUiUi(unsigned int a, unsigned int b);
extern int ENEMYSTATS_GetAttack__FPC20EnemyStats_EnemyDataUi(void *enemy, unsigned int index);

int ENEMYSTATS_GetAttackData__FUiUiUi(unsigned int first, unsigned int second, unsigned int third)
{
    return ENEMYSTATS_GetAttack__FPC20EnemyStats_EnemyDataUi(ENEMYSTATS_GetEnemy__FUiUi(third, first), second);
}
