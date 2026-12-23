/* GCLASER_InitType__FP8MobyType -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the materials of the giant laser and registers its particle systems.
 */

struct MobyType;

extern int g_ParticleTextureHandles[];
extern int D_L24_00221400;
extern int D_L24_0022145C;
extern int D_L24_002214B4;
extern unsigned int g_GCLaser_beamMat;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);

/* Additive particle material on the effects layer. */
static __inline__ unsigned int GlowMaterial(int texture)
{
    return DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x18, texture, 0, 0, 1, 1, 0, 3, 10, 0);
}

void GCLASER_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int beam = GlowMaterial(g_ParticleTextureHandles[60]);

    D_L24_00221400 = DUST_RegisterParticleSystem__FUi(beam);
    D_L24_0022145C = DUST_RegisterParticleSystem__FUi(GlowMaterial(g_ParticleTextureHandles[96]));
    D_L24_002214B4 = DUST_RegisterParticleSystem__FUi(GlowMaterial(g_ParticleTextureHandles[89]));
    g_GCLaser_beamMat = beam;
}
