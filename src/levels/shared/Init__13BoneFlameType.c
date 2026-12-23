/* Init__13BoneFlameType -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the fire, smoke and smoke highlight materials of the effect the first
 * time it runs and registers a dust particle system for each of them.
 */

/* Set once the static material of the same rank below exists. */
extern int D_L07_00397738;
extern int D_L07_0039773C;
extern int D_L07_00397740;

/* The function's static materials; their retail names contain a dot, so they are
 * given as assembler names. */
extern unsigned int fireMat __asm__("_Q210EffectType23Init__13BoneFlameType.0$fireMat");
extern unsigned int smokeMat __asm__("_Q210EffectType23Init__13BoneFlameType.1$smokeMat");
extern unsigned int smokeHigglightMat __asm__("_Q210EffectType23Init__13BoneFlameType.2$smokeHigglightMat");

extern int D_L07_00311F7C;
extern int D_L07_00311F64;
extern unsigned int D_L07_0025C6F8;
extern unsigned int D_L07_0025C6FC;
extern unsigned int D_L07_0025C700;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);

void Init__13BoneFlameType(void)
{
    if (!D_L07_00397738) {
        fireMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, D_L07_00311F7C, 0, 0, 1, 1, 0, 3, 10, 0);
        D_L07_00397738 = 1;
    }
    D_L07_0025C6F8 = DUST_RegisterParticleSystem__FUi(fireMat);

    if (!D_L07_0039773C) {
        smokeMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, D_L07_00311F64, 0, 0, 1, 1, 0, 1, 10, 0);
        D_L07_0039773C = 1;
    }
    D_L07_0025C6FC = DUST_RegisterParticleSystem__FUi(smokeMat);

    if (!D_L07_00397740) {
        smokeHigglightMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, D_L07_00311F64, 0, 0, 1, 1, 0, 3, 10, 0);
        D_L07_00397740 = 1;
    }
    D_L07_0025C700 = DUST_RegisterParticleSystem__FUi(smokeHigglightMat);
}
