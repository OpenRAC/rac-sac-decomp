/* GCS_RefreshEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupePC22GCS_EnemyMissileConfig -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds the config block to the troupe and derives the scale, reciprocal and
 * product coefficients used by the enemy missile actors.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1203D8.c.
 */
typedef struct {
    float value_00;
    char pad_04[4];
    float value_08;
    float value_0C;
    char pad_10[4];
    float value_14;
    char pad_18[0xC];
    float value_24;
    float value_28;
    float value_2C;
    float value_30;
    char pad_34[0x24];
    float value_58;
} GCS_EnemyMissileConfig;

typedef struct {
    char pad_00[0x1C];
    void *model_1C;             /* 0x1C */
    char pad_20[4];
    const GCS_EnemyMissileConfig *config_24;  /* 0x24 */
    float recip_28;             /* 0x28 */
    float scale_2C;             /* 0x2C */
    float scale_30;             /* 0x30 */
    char pad_34[4];
    float scale_38;             /* 0x38 */
    float recip_3C;             /* 0x3C */
    float scale_40;             /* 0x40 */
    float scale_44;             /* 0x44 */
    float square_48;            /* 0x48 */
} GCS_EnemyMissileActorTroupe;

extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *model, int index);

void GCS_RefreshEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupePC22GCS_EnemyMissileConfig(GCS_EnemyMissileActorTroupe *self, const GCS_EnemyMissileConfig *config)
{
    float scaled = config->value_0C * LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(self->model_1C, 0);

    self->config_24 = config;
    self->recip_28 = 1.0f / config->value_00;
    self->scale_2C = scaled;
    self->scale_30 = -config->value_24 * config->value_0C;
    self->scale_38 = config->value_14 * config->value_0C;
    self->recip_3C = 1.0f / config->value_30;
    self->scale_40 = config->value_08 * config->value_2C;
    self->scale_44 = config->value_08 * config->value_28 - self->scale_40;
    self->square_48 = config->value_58 * config->value_58;
}
