/* GCS_FIRECRACKER_GetBuiltinMaterial__FP24GCS_FIRECRACKER_MaterialPC29GCS_FIRECRACKER_BuiltinConfig -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the materials of a built-in firecracker by putting the texture of each
 * part into its material. The fourth material is optional.
 */

typedef struct GCS_FIRECRACKER_Part {
    int texture;                    /* 0x00 */
    unsigned int material;          /* 0x04 */
} GCS_FIRECRACKER_Part;

typedef struct GCS_FIRECRACKER_BuiltinConfig {
    int unk_00;                     /* 0x00 */
    GCS_FIRECRACKER_Part part[4];   /* 0x04 */
} GCS_FIRECRACKER_BuiltinConfig;

typedef struct GCS_FIRECRACKER_Material {
    unsigned int part[4];           /* 0x00 */
} GCS_FIRECRACKER_Material;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void GCS_FIRECRACKER_GetBuiltinMaterial__FP24GCS_FIRECRACKER_MaterialPC29GCS_FIRECRACKER_BuiltinConfig(
    GCS_FIRECRACKER_Material *out, const GCS_FIRECRACKER_BuiltinConfig *config)
{
    int texture0 = g_ParticleTextureHandles[config->part[0].texture];
    int texture1 = g_ParticleTextureHandles[config->part[1].texture];
    int texture2 = g_ParticleTextureHandles[config->part[2].texture];
    int texture3 = g_ParticleTextureHandles[config->part[3].texture];

    out->part[0] = DRAW_SetMaterialTexHandle__FUii(config->part[0].material, texture0);
    out->part[1] = DRAW_SetMaterialTexHandle__FUii(config->part[1].material, texture1);
    out->part[2] = DRAW_SetMaterialTexHandle__FUii(config->part[2].material, texture2);
    out->part[3] = config->part[3].material != 0
        ? DRAW_SetMaterialTexHandle__FUii(config->part[3].material, texture3) : 0;
}
