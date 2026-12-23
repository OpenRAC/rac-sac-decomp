/* electricXplo_RegisterParts__Fv -- 516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the electric explosion's five spark systems and its streak system
 * once, each with its own material.
 */

extern int D_L03_002954BC;
extern int D_L03_002954C0;
extern int D_L03_002954C4;
extern int D_L03_002954C8;
extern int D_L03_002954CC;
extern int D_L03_002954D0;
extern int D_L03_0035060C;
extern int D_L03_00350324;
extern int D_L03_00350398;
extern int D_L03_00350318;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int SparkSpriteNew_RegisterParticleSystem__FUi(unsigned int material);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);

void electricXplo_RegisterParts__Fv(void)
{
    if (D_L03_002954BC == -1) {
        D_L03_002954BC = SparkSpriteNew_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                0xB, D_L03_0035060C, 0, 0, 1, 1, 1, 1, 10, 0));
    }
    if (D_L03_002954C0 == -1) {
        D_L03_002954C0 = SparkSpriteNew_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                0xB, D_L03_00350324, 0, 0, 1, 1, 0, 3, 10, 0));
    }
    if (D_L03_002954C4 == -1) {
        D_L03_002954C4 = SparkSpriteNew_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                0x10, D_L03_00350398, 0, 0, 1, 1, 0, 1, 10, 0));
    }
    if (D_L03_002954C8 == -1) {
        D_L03_002954C8 = SparkSpriteNew_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                0x11, D_L03_00350398, 0, 0, 1, 1, 0, 3, 10, 0));
    }
    if (D_L03_002954CC == -1) {
        D_L03_002954CC = SparkSpriteNew_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                0x12, D_L03_00350318, 0, 0, 1, 1, 0, 3, 10, 0));
    }
    if (D_L03_002954D0 == -1) {
        D_L03_002954D0 = STREAK_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                0x12, D_L03_00350318, 0, 0, 1, 1, 0, 3, 10, 0));
    }
}
