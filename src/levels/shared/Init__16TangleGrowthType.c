/* Init__16TangleGrowthType -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the actor troupe of the tangle growth, registers the confetti and
 * dust particle systems with their draw materials.
 */

struct TangleGrowthType;
struct Confetti_EmitterConfig;

extern int D_L01_003B31E8[];
extern int D_L01_002AF358[];
extern int D_L01_0026CF08;
extern struct Confetti_EmitterConfig D_L01_0026CF20;
extern int D_L01_0026CFB0;
extern int D_L01_0026CFD8;

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(int handle);
extern int Confetti_Register__FUi(unsigned int handle);
extern void Confetti_RefreshConfig__FP22Confetti_EmitterConfig(struct Confetti_EmitterConfig *config);

void Init__16TangleGrowthType(struct TangleGrowthType *self)
{
    unsigned int material;

    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L01_003B31E8, D_L01_002AF358);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[0xCC], 0, 1, 0, 1, 0, 1, 6, 0);
    D_L01_0026CF08 = Confetti_Register__FUi(material);
    Confetti_RefreshConfig__FP22Confetti_EmitterConfig(&D_L01_0026CF20);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[0x35], 0, 0, 1, 0, 0, 1, 5, 0);
    D_L01_0026CFB0 = DUST_RegisterParticleSystem__FUi(material);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[6], 0, 0, 1, 0, 0, 1, 5, 0);
    D_L01_0026CFD8 = DUST_RegisterParticleSystem__FUi(material);
}
