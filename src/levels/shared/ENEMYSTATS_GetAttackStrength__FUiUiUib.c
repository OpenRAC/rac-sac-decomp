/* ENEMYSTATS_GetAttackStrength__FUiUiUib -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the enemy record for the third and first arguments, then returns
 * the word at offset 0x0C of its attack entry for the second argument.
 *
 * Adapted from rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_0EEFF8.c.
 */

struct EnemyStats_Attack {
    unsigned char pad_00[0x0C];
    int strength;              /* 0x0C */
};

extern void *ENEMYSTATS_GetEnemy__FUiUi(unsigned int a, unsigned int b);
extern struct EnemyStats_Attack *ENEMYSTATS_GetAttack__FPC20EnemyStats_EnemyDataUi(void *enemy, unsigned int index);

int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int first, unsigned int second, unsigned int third,
    unsigned char unused_flag)
{
    void *enemy;
    struct EnemyStats_Attack *attack;

    enemy = ENEMYSTATS_GetEnemy__FUiUi(third, first);
    attack = ENEMYSTATS_GetAttack__FPC20EnemyStats_EnemyDataUi(enemy, second);
    return attack->strength;
}
