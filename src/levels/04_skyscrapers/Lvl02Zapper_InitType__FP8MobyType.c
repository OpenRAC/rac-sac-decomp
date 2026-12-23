/* Lvl02Zapper_InitType__FP8MobyType -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the zapper's spark particles and the electric systems of its two
 * arcs, which share one material.
 */

struct MobyType;

typedef struct ElectricParams {
    char pad_00[0x10];
    unsigned int system;            /* 0x10 */
} ElectricParams;

extern int g_ParticleTextureHandles[];
extern unsigned int D_L04_0028A93C;
extern ElectricParams D_L04_0028A940;
extern ElectricParams D_L04_0028A988;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern unsigned int Electric_RegisterSystem__FUi(unsigned int material);

static __inline__ void RegisterArc(ElectricParams *params, unsigned int material)
{
    params->system = Electric_RegisterSystem__FUi(material);
}

void Lvl02Zapper_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int material;

    D_L04_0028A93C = SPARK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, g_ParticleTextureHandles[96], 0, 0, 0, 1, 0, 2, 0, 0));
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[64], 0, 1, 1, 0, 1, 3, 6, 0);
    RegisterArc(&D_L04_0028A940, material);
    RegisterArc(&D_L04_0028A988, material);
}
