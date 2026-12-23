/* ENEMYSTATS_GetEnemy__FUiUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the statistics of an enemy in the table of a level, or returns null.
 */

typedef struct EnemyStats_EnemyData {
    unsigned int id;            /* 0x00 */
    float health[2];            /* 0x04: normal, replay */
    char pad_0C[0xC0];
} EnemyStats_EnemyData;

extern EnemyStats_EnemyData *ENEMYSTATS_GetLevelData__FUiPUi(unsigned int level, unsigned int *count);

EnemyStats_EnemyData *ENEMYSTATS_GetEnemy__FUiUi(unsigned int level, unsigned int enemy)
{
    unsigned int count;
    unsigned int i;
    EnemyStats_EnemyData *table = ENEMYSTATS_GetLevelData__FUiPUi(level, &count);

    for (i = 0; i < count; i++) {
        if (table[i].id == enemy)
            return &table[i];
    }
    return 0;
}
