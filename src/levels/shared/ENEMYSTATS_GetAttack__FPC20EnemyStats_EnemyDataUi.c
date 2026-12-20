/* ENEMYSTATS_GetAttack__FPC20EnemyStats_EnemyDataUi -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans the six 0x20-byte attack entries of an enemy stats block for the
 * given id and returns the matching entry, or null when none matches.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_114718.c.
 */

typedef struct EnemyAttackEntry {
    unsigned char pad_00[8];
    int id_08;                  /* 0x08 */
    unsigned char pad_0c[0x14];
} EnemyAttackEntry;

struct EnemyStats_EnemyData {
    unsigned char pad_00[0xC];
    EnemyAttackEntry entries[6];   /* 0x0C, stride 0x20 */
};

EnemyAttackEntry *ENEMYSTATS_GetAttack__FPC20EnemyStats_EnemyDataUi(
    const struct EnemyStats_EnemyData *stats, unsigned int value)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        if (stats->entries[i].id_08 == value) {
            return &stats->entries[i];
        }
    }
    return 0;
}
