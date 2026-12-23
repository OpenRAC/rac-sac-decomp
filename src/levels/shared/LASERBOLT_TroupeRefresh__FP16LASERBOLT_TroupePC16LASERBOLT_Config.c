/* LASERBOLT_TroupeRefresh__FP16LASERBOLT_TroupePC16LASERBOLT_Config -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a laser bolt troupe a new configuration and looks up the textures of its
 * two materials.
 */

typedef struct LASERBOLT_Config {
    char pad_00[0x74];
    int firecracker;            /* 0x74 */
    char pad_78[8];
    int boltTexture;            /* 0x80 */
    unsigned int boltMaterial;  /* 0x84 */
    char pad_88[0xC];
    int glowTexture;            /* 0x94 */
    unsigned int glowMaterial;  /* 0x98 */
} LASERBOLT_Config;

typedef struct LASERBOLT_Troupe {
    char pad_00[0x1C];
    const LASERBOLT_Config *config; /* 0x1C */
    char pad_20[0x1C];
    unsigned int boltMaterial;  /* 0x3C */
    unsigned int glowMaterial;  /* 0x40 */
} LASERBOLT_Troupe;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void LASERBOLT_TroupeRefresh__FP16LASERBOLT_TroupePC16LASERBOLT_Config(LASERBOLT_Troupe *troupe, const LASERBOLT_Config *config)
{
    troupe->config = config;
    troupe->boltMaterial = DRAW_SetMaterialTexHandle__FUii(config->boltMaterial, g_ParticleTextureHandles[config->boltTexture]);
    troupe->glowMaterial = DRAW_SetMaterialTexHandle__FUii(config->glowMaterial, g_ParticleTextureHandles[config->glowTexture]);
}
