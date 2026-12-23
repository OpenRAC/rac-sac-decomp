/* LASERBOLTQWARK_TroupeRefresh__FP21LASERBOLTQWARK_TroupePC21LASERBOLTQWARK_Config -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches a configuration to a group of bolts and builds its two materials with
 * their particle textures.
 */

typedef struct LASERBOLTQWARK_Config {
    char pad_00[0x80];
    int texture0;                           /* 0x80 */
    unsigned int material0;                 /* 0x84 */
    char pad_88[0x14];
    int texture1;                           /* 0x9C */
    unsigned int material1;                 /* 0xA0 */
} LASERBOLTQWARK_Config;

typedef struct LASERBOLTQWARK_Troupe {
    char pad_00[0x1C];
    const LASERBOLTQWARK_Config *config;    /* 0x1C */
    char pad_20[0x1C];
    unsigned int material0;                 /* 0x3C */
    unsigned int material1;                 /* 0x40 */
} LASERBOLTQWARK_Troupe;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void LASERBOLTQWARK_TroupeRefresh__FP21LASERBOLTQWARK_TroupePC21LASERBOLTQWARK_Config(
    LASERBOLTQWARK_Troupe *troupe, const LASERBOLTQWARK_Config *config)
{
    troupe->config = config;
    troupe->material0 = DRAW_SetMaterialTexHandle__FUii(config->material0, g_ParticleTextureHandles[config->texture0]);
    troupe->material1 = DRAW_SetMaterialTexHandle__FUii(config->material1, g_ParticleTextureHandles[config->texture1]);
}
