/* ENEMYSTATS_GetAttackDamage__FUiUiUib -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the damage of an enemy's attack in a level, for normal or replay mode.
 */

struct EnemyStats_EnemyData;

typedef struct EnemyStats_Attack {
    float damage[2];            /* 0x00: normal, replay */
} EnemyStats_Attack;

extern const struct EnemyStats_EnemyData *ENEMYSTATS_GetEnemy__FUiUi(unsigned int level, unsigned int enemy);
extern const EnemyStats_Attack *ENEMYSTATS_GetAttack__FPC20EnemyStats_EnemyDataUi(
    const struct EnemyStats_EnemyData *enemy, unsigned int attack);

float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay)
{
    return ENEMYSTATS_GetAttack__FPC20EnemyStats_EnemyDataUi(
        ENEMYSTATS_GetEnemy__FUiUi(level, enemy), attack)->damage[replay];
}
