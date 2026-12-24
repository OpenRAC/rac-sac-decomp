/* GCS_RefreshPlayerMissileActorTroupe__FP28GCS_PlayerMissileActorTroupePC23GCS_PlayerMissileConfig -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches its settings to a troupe of player missiles and works out the values that depend on
 * them: the scale, the offset and the radius of the model, and the rate of ageing.
 */

typedef struct GCS_PlayerMissileConfig {
    float lifetime;                         /* 0x00 */
    char pad_04[8];
    float scale;                            /* 0x0C */
    char pad_10[4];
    float radius;                           /* 0x14 */
    char pad_18[0x10];
    float offset;                           /* 0x28 */
} GCS_PlayerMissileConfig;

typedef struct GCS_PlayerMissileActorTroupe {
    char pad_00[0x1C];
    void *model;                            /* 0x1C */
    char pad_20[4];
    const GCS_PlayerMissileConfig *config;      /* 0x24 */
    float ageRate;                          /* 0x28 */
    float modelScale;                       /* 0x2C */
    float modelOffset;                      /* 0x30 */
    char pad_34[4];
    float modelRadius;                      /* 0x38 */
} GCS_PlayerMissileActorTroupe;

extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(void *model, int i);

void GCS_RefreshPlayerMissileActorTroupe__FP28GCS_PlayerMissileActorTroupePC23GCS_PlayerMissileConfig(GCS_PlayerMissileActorTroupe *troupe, const GCS_PlayerMissileConfig *config)
{
    float scale = config->scale * LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(troupe->model, 0);

    troupe->config = config;
    troupe->ageRate = 1.0f / config->lifetime;
    troupe->modelScale = scale;
    troupe->modelOffset = -config->offset * config->scale;
    troupe->modelRadius = config->radius * config->scale;
}
