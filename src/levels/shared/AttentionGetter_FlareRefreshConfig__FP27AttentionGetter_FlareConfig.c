/* AttentionGetter_FlareRefreshConfig__FP27AttentionGetter_FlareConfig -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the texture of an attention getter flare into its material, then refreshes the
 * configuration of its two flare cards.
 */

typedef struct FLARE_ClusterConfig {
    float baseSize;                         /* 0x00 */
} FLARE_ClusterConfig;

typedef struct AttentionGetter_FlareConfig {
    unsigned int texture;                   /* 0x00 */
    unsigned int material;                  /* 0x04 */
    FLARE_ClusterConfig cluster;            /* 0x08 */
} AttentionGetter_FlareConfig;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void FLARE_RefreshConfig__FP19FLARE_ClusterConfigi(FLARE_ClusterConfig *config, int cards);

void AttentionGetter_FlareRefreshConfig__FP27AttentionGetter_FlareConfig(AttentionGetter_FlareConfig *config)
{
    config->material = DRAW_SetMaterialTexHandle__FUii(config->material, g_ParticleTextureHandles[config->texture]);
    FLARE_RefreshConfig__FP19FLARE_ClusterConfigi(&config->cluster, 2);
}
