/* GCSENEMY_Reset__Fv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the troupes of the enemies' missiles and bombs, and reads the enemies'
 * configuration again.
 */

typedef struct GCS_EnemyMissileActorTroupe {
    char pad_00[0x4C];
} GCS_EnemyMissileActorTroupe;

typedef struct GCS_EnemyBombTroupe {
    char pad_00[0x4C];
} GCS_EnemyBombTroupe;

extern GCS_EnemyMissileActorTroupe g_gcsenemy_gun_missile_troupe[2];
extern GCS_EnemyBombTroupe g_gcsenemy_gun_bomb_troupe[1];

extern void GCS_ResetEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupe(
    GCS_EnemyMissileActorTroupe *troupe);

extern void GCS_ResetEnemyBombTroupe__FP19GCS_EnemyBombTroupe(GCS_EnemyBombTroupe *troupe);
extern void GCSENEMY_RefreshConfig__Fv(void);

void GCSENEMY_Reset__Fv(void)
{
    unsigned int i;

    for (i = 0; i < sizeof(g_gcsenemy_gun_missile_troupe) / sizeof(g_gcsenemy_gun_missile_troupe[0]);
         i++)
        GCS_ResetEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupe(
            &g_gcsenemy_gun_missile_troupe[i]);
    for (i = 0; i < sizeof(g_gcsenemy_gun_bomb_troupe) / sizeof(g_gcsenemy_gun_bomb_troupe[0]); i++)
        GCS_ResetEnemyBombTroupe__FP19GCS_EnemyBombTroupe(&g_gcsenemy_gun_bomb_troupe[i]);
    GCSENEMY_RefreshConfig__Fv();
}
