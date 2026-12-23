/* RoboRatchetCrossbowShot_InitType__FP8MobyType -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the line and spark particle systems of the crossbow shot and gives
 * its glow materials their textures.
 */

struct MobyType;
struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

typedef int (*TesselateCallback)(void *particles, int count, const struct PAR_Group *group,
    const struct PAR_UpdateAndTesselateContext *context);

extern int g_ParticleTextureHandles[];
extern unsigned int g_crossbowDart_glowMaterial;
extern unsigned int g_crossbowDart_glowMaterial2;
extern int D_L30_0025DF54;
extern int D_L30_0025DF58;
extern int D_L30_0025DF5C;
extern int D_L30_0025DF60;
extern struct MobyType *D_L30_0025DF64;
extern unsigned int D_L30_0039E5F0[2];

extern int Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *particles, int count,
    const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend, TesselateCallback callback);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int SparkSpriteNew_RegisterParticleSystem__FUi(unsigned int material);

void RoboRatchetCrossbowShot_InitType__FP8MobyType(struct MobyType *type)
{
    D_L30_0025DF54 = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        11, g_ParticleTextureHandles[7], 0, 0, 1, 1,
        Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    D_L30_0025DF58 = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        10, g_ParticleTextureHandles[84], 0, 0, 0, 3,
        Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);

    g_crossbowDart_glowMaterial = DRAW_SetMaterialTexHandle__FUii(g_crossbowDart_glowMaterial, g_ParticleTextureHandles[289]);
    g_crossbowDart_glowMaterial2 = DRAW_SetMaterialTexHandle__FUii(g_crossbowDart_glowMaterial2, g_ParticleTextureHandles[27]);
    D_L30_0039E5F0[0] = DRAW_SetMaterialTexHandle__FUii(D_L30_0039E5F0[0], g_ParticleTextureHandles[36]);
    D_L30_0039E5F0[1] = DRAW_SetMaterialTexHandle__FUii(D_L30_0039E5F0[1], g_ParticleTextureHandles[207]);

    if (D_L30_0025DF5C == -1) {
        D_L30_0025DF5C = SparkSpriteNew_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                16, g_ParticleTextureHandles[126], 0, 0, 1, 1, 0, 1, 10, 0));
    }
    if (D_L30_0025DF60 == -1) {
        D_L30_0025DF60 = SparkSpriteNew_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                17, g_ParticleTextureHandles[126], 0, 0, 1, 1, 0, 3, 10, 0));
    }
    D_L30_0025DF64 = type;
}
