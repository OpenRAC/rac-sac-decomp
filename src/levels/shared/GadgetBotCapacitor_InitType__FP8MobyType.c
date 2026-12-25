/* GadgetBotCapacitor_InitType__FP8MobyType -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the materials of the capacitor's effects and registers its electric
 * line, its electric arcs and its sparks with them.
 */

struct MobyType;

typedef struct ElectricParams {
    char pad_00[0x10];
    unsigned int system;            /* 0x10 */
} ElectricParams;

extern int g_ParticleTextureHandles[];
extern unsigned int D_L04_00289C08;
extern unsigned int D_L04_00289C0C;
extern ElectricParams D_L04_00289C48;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int ElectricLine_Register__FUi(unsigned int material);
extern unsigned int Electric_RegisterSystem__FUi(unsigned int material);
extern unsigned int SPARK_RegisterParticleSystem__FUi(unsigned int material);

static __inline__ void RegisterArcs(ElectricParams *params, unsigned int material)
{
    params->system = Electric_RegisterSystem__FUi(material);
}

void GadgetBotCapacitor_InitType__FP8MobyType(struct MobyType *type)
{
    D_L04_00289C08 = ElectricLine_Register__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[73], 0, 1, 1, 0, 0, 3, 4, 0));
    RegisterArcs(&D_L04_00289C48, DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, g_ParticleTextureHandles[64], 0, 1, 1, 0, 1, 3, 6, 0));
    D_L04_00289C0C = SPARK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[96], 0, 0, 0, 1, 0, 2, 0, 0));
}
