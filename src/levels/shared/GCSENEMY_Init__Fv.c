/* GCSENEMY_Init__Fv -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the missile and bomb enemy troupes for the giant Clank level from their
 * static configuration tables, using one shared material.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0FE260.c.
 */

typedef struct GCSEnemyMissileSpec {
    int modelId;        /* 0x00 */
    char pad04[4];
    char cfg[0x78];     /* 0x08 */
} GCSEnemyMissileSpec;

typedef struct GCSEnemyTroupe {
    char pad00[0x4C];
} GCSEnemyTroupe;

extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(void *mat, unsigned int a, unsigned int b, int c);
extern void LWMODEL_MaterialReset__FP16LWMODEL_Material(void *mat);
extern void GCS_CreateEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupe18GCS_MissileModelIDPC16LWMODEL_MaterialPC22GCS_EnemyMissileConfig(void *troupe, int modelId, void *mat, void *cfg);
extern void GCS_RefreshEnemyBombConfig__FP19GCS_EnemyBombConfig(void *cfg);
extern void GCS_CreateEnemyBombTroupe__FP19GCS_EnemyBombTroupe15GCS_BombModelIDPC16LWMODEL_MaterialPC19GCS_EnemyBombConfig(void *troupe, int modelId, void *mat, void *cfg);

extern GCSEnemyMissileSpec D_L24_0025ACF8[];
extern GCSEnemyTroupe g_gcsenemy_gun_missile_troupe[];
extern GCSEnemyTroupe g_gcsenemy_gun_bomb_troupe[];
extern char D_L24_00358E3C[];

void GCSENEMY_Init__Fv(void)
{
    char mat[0x10];
    char *cfg;
    unsigned int i;

    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(mat, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(mat);
    for (i = 0; i < 2; i++) {
        GCS_CreateEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupe18GCS_MissileModelIDPC16LWMODEL_MaterialPC22GCS_EnemyMissileConfig(&g_gcsenemy_gun_missile_troupe[i], D_L24_0025ACF8[i].modelId, mat, D_L24_0025ACF8[i].cfg);
    }
    for (i = 0; i < 1; i++) {
        cfg = D_L24_00358E3C + i * 0x154;
        GCS_RefreshEnemyBombConfig__FP19GCS_EnemyBombConfig(cfg);
        GCS_CreateEnemyBombTroupe__FP19GCS_EnemyBombTroupe15GCS_BombModelIDPC16LWMODEL_MaterialPC19GCS_EnemyBombConfig(&g_gcsenemy_gun_bomb_troupe[i], *(int *)(cfg - 12), mat, cfg);
    }
}
