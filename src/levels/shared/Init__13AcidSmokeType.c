/* Init__13AcidSmokeType -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the fire, smoke and smoke highlight materials of the effect the first
 * time it runs and registers a dust particle system for each of them.
 */

/* Set once the static material of the same rank below exists. */
extern int D_L07_00397720;
extern int D_L07_00397724;
extern int D_L07_00397728;

/* The function's static materials; their retail names contain a dot, so they are
 * given as assembler names. */
extern unsigned int fireMat __asm__("_Q210EffectType23Init__13AcidSmokeType.0$fireMat");
extern unsigned int smokeMat __asm__("_Q210EffectType23Init__13AcidSmokeType.1$smokeMat");
extern unsigned int smokeHigglightMat __asm__("_Q210EffectType23Init__13AcidSmokeType.2$smokeHigglightMat");

extern int D_L07_003122AC;
extern int D_L07_00312014;
extern unsigned int D_L07_0025C548;
extern unsigned int D_L07_0025C54C;
extern unsigned int D_L07_0025C550;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);

void Init__13AcidSmokeType(void)
{
    if (!D_L07_00397720) {
        fireMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, D_L07_003122AC, 0, 0, 1, 1, 0, 3, 10, 0);
        D_L07_00397720 = 1;
    }
    D_L07_0025C548 = DUST_RegisterParticleSystem__FUi(fireMat);

    if (!D_L07_00397724) {
        smokeMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, D_L07_00312014, 0, 0, 1, 1, 0, 1, 10, 0);
        D_L07_00397724 = 1;
    }
    D_L07_0025C54C = DUST_RegisterParticleSystem__FUi(smokeMat);

    if (!D_L07_00397728) {
        smokeHigglightMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, D_L07_00312014, 0, 0, 1, 1, 0, 3, 10, 0);
        D_L07_00397728 = 1;
    }
    D_L07_0025C550 = DUST_RegisterParticleSystem__FUi(smokeHigglightMat);
}
