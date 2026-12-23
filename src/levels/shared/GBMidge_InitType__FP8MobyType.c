/* GBMidge_InitType__FP8MobyType -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the energy and electric particle systems used by the midges.
 */

typedef struct ElectricConfig {
    char pad_00[0x10];
    unsigned int system;                    /* 0x10 */
} ElectricConfig;

struct MobyType;

extern int g_ParticleTextureHandles[];
extern unsigned int D_L20_00206AF4;
extern ElectricConfig D_L20_00206AF8;
extern unsigned int EnergyEffect_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(int layer, int texture, int zwrite, int colorKey, int bloom, int blend);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int Electric_RegisterSystem__FUi(unsigned int material);

static __inline__ void RegisterElectric(ElectricConfig *config, unsigned int material)
{
    config->system = Electric_RegisterSystem__FUi(material);
}

void GBMidge_InitType__FP8MobyType(struct MobyType *type)
{
    D_L20_00206AF4 = EnergyEffect_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(16, g_ParticleTextureHandles[259], 0, 0, 0, 3);
    RegisterElectric(&D_L20_00206AF8, DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[63], 0, 0, 1, 1, 1, 3, 0, 0));
}
