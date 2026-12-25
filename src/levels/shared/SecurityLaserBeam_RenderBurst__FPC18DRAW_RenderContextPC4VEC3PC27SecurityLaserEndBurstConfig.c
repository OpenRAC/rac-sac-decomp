/* SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the material of the burst texture, then draws the burst with it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct SecurityLaserEndBurstConfig {
    char pad_00[0x14];
    int texture;                /* 0x14 */
} SecurityLaserEndBurstConfig;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfigUi(const DRAW_RenderContext *context, const VEC3 *pos, const SecurityLaserEndBurstConfig *config, unsigned int material);

void SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfig(const DRAW_RenderContext *context, const VEC3 *pos, const SecurityLaserEndBurstConfig *config)
{
    unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[config->texture], 0, 1, 1, 1, 0, 2, 10, 0);

    SecurityLaserBeam_RenderBurst__FPC18DRAW_RenderContextPC4VEC3PC27SecurityLaserEndBurstConfigUi(context, pos, config, material);
}
