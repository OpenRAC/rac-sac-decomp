/* RATCHET_PostInit__FP6PLAYER -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finishes the setup of Ratchet: his slide, grind rail and swim parts, the splashes and
 * the three particle systems he uses.
 */

typedef struct RATCHET RATCHET;

extern int g_ParticleTextureHandles[];
extern int D_L03_00295F80;
extern int D_L03_00295F84;
extern int D_L03_00295F7C;
extern void SLIDE_PostInit__FP7RATCHET(RATCHET *self);
extern void GRINDRAIL_PostInit__FP7RATCHET(RATCHET *self);
extern void SWIM_PostInit__Fv(void);
extern void Splash_Init__Fv(void);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int SparkSpriteNew_RegisterParticleSystem__FUi(unsigned int material);
extern int SparkSpriteNew_RegisterFlatParticleSystem__FUi(unsigned int material);

void RATCHET_PostInit__FP6PLAYER(RATCHET *self)
{
    SLIDE_PostInit__FP7RATCHET(self);
    GRINDRAIL_PostInit__FP7RATCHET(self);
    SWIM_PostInit__Fv();
    Splash_Init__Fv();
    D_L03_00295F80 = SparkSpriteNew_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, g_ParticleTextureHandles[53], 0, 0, 0, 1, 0, 1, 0, 0));
    D_L03_00295F84 = SparkSpriteNew_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, g_ParticleTextureHandles[125], 0, 0, 0, 1, 0, 1, 0, 0));
    D_L03_00295F7C = SparkSpriteNew_RegisterFlatParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, g_ParticleTextureHandles[264], 0, 0, 0, 1, 0, 3, 0, 0));
}
