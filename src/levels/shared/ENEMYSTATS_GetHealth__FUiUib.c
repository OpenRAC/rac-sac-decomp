/* ENEMYSTATS_GetHealth__FUiUib -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the health of an enemy in a level, for normal or replay mode.
 */

typedef struct EnemyStats_EnemyData {
    unsigned int id;            /* 0x00 */
    float health[2];            /* 0x04: normal, replay */
    char pad_0C[0xC0];
} EnemyStats_EnemyData;

extern const EnemyStats_EnemyData *ENEMYSTATS_GetEnemy__FUiUi(unsigned int level, unsigned int enemy);

float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay)
{
    return ENEMYSTATS_GetEnemy__FUiUi(level, enemy)->health[replay];
}
