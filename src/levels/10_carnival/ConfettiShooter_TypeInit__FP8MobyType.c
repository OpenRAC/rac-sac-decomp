/* ConfettiShooter_TypeInit__FP8MobyType -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the confetti material and registers the confetti emitter with it.
 */

struct MobyType;
struct Confetti_EmitterConfig;

extern int D_L10_00327918;
extern unsigned int D_L10_0026D3D0;
extern struct Confetti_EmitterConfig D_L10_0026D3D8;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void Confetti_RefreshConfig__FP22Confetti_EmitterConfig(struct Confetti_EmitterConfig *config);
extern unsigned int Confetti_Register__FUi(unsigned int material);

void ConfettiShooter_TypeInit__FP8MobyType(struct MobyType *type)
{
    unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, D_L10_00327918, 0, 0, 0, 1, 0, 1, 6, 0);

    Confetti_RefreshConfig__FP22Confetti_EmitterConfig(&D_L10_0026D3D8);
    D_L10_0026D3D0 = Confetti_Register__FUi(material);
}
