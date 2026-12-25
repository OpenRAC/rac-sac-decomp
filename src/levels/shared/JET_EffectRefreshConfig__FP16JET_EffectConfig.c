/* JET_EffectRefreshConfig__FP16JET_EffectConfig -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings the derived values of a jet effect up to date: the texture of its material, its
 * flare cluster and its two flames.
 */

typedef struct FLARE_ClusterConfig {
    char pad_00[0xA8];
} FLARE_ClusterConfig;

typedef struct JET_FlameBlendedConfig {
    char pad_00[0x7C];
} JET_FlameBlendedConfig;

typedef struct JET_EffectConfig {
    int texture;                                /* 0x00 */
    unsigned int material;                      /* 0x04 */
    char pad_08[0x8];
    FLARE_ClusterConfig flare;                  /* 0x10 */
    JET_FlameBlendedConfig flames[2];           /* 0xB8 */
} JET_EffectConfig;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void FLARE_RefreshConfig__FP19FLARE_ClusterConfigi(FLARE_ClusterConfig *config, int count);
extern void JET_FlameRefreshConfig__FP22JET_FlameBlendedConfig(JET_FlameBlendedConfig *config);

void JET_EffectRefreshConfig__FP16JET_EffectConfig(JET_EffectConfig *config)
{
    unsigned int i;

    config->material = DRAW_SetMaterialTexHandle__FUii(config->material, g_ParticleTextureHandles[config->texture]);
    FLARE_RefreshConfig__FP19FLARE_ClusterConfigi(&config->flare, 2);
    for (i = 0; i < 2; i++)
        JET_FlameRefreshConfig__FP22JET_FlameBlendedConfig(&config->flames[i]);
}
