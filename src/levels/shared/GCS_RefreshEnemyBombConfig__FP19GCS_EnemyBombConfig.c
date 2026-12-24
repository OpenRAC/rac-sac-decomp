/* GCS_RefreshEnemyBombConfig__FP19GCS_EnemyBombConfig -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the materials of an enemy bomb's two jets and of its ring their textures, and refreshes
 * the settings of the flames and of the ring.
 */

typedef struct JET_FlameConfig {
    char pad_00[0x3C];
} JET_FlameConfig;

typedef struct GCSPAR_RingEmitterConfig GCSPAR_RingEmitterConfig;

typedef struct GCS_BombJet {
    int texture;                            /* 0x00 */
    unsigned int material;                  /* 0x04 */
    int field_08;
    JET_FlameConfig flame;                  /* 0x0C */
} GCS_BombJet;

typedef struct GCS_EnemyBombConfig {
    char pad_00[0x60];
    GCS_BombJet jets[2];                    /* 0x60 */
    int ringTexture;                        /* 0xF0 */
    unsigned int ringMaterial;              /* 0xF4 */
    char pad_F8[0xC];
    char ring[4];                           /* 0x104: a GCSPAR_RingEmitterConfig */
} GCS_EnemyBombConfig;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void JET_FlameRefreshConfig__FP15JET_FlameConfig(JET_FlameConfig *config);
extern void GCSPAR_RingRefreshConfig__FP24GCSPAR_RingEmitterConfig(GCSPAR_RingEmitterConfig *config);

void GCS_RefreshEnemyBombConfig__FP19GCS_EnemyBombConfig(GCS_EnemyBombConfig *config)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        config->jets[i].material = DRAW_SetMaterialTexHandle__FUii(config->jets[i].material, g_ParticleTextureHandles[config->jets[i].texture]);
        JET_FlameRefreshConfig__FP15JET_FlameConfig(&config->jets[i].flame);
    }
    config->ringMaterial = DRAW_SetMaterialTexHandle__FUii(config->ringMaterial, g_ParticleTextureHandles[config->ringTexture]);
    GCSPAR_RingRefreshConfig__FP24GCSPAR_RingEmitterConfig((GCSPAR_RingEmitterConfig *)config->ring);
}
