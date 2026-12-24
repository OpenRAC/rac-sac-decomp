/* Explosion_RegisterSystems__Fv -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the four spark particle systems of the explosions once, storing each
 * returned handle in its slot.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Ink_Init__Fv.c.
 */

/* The particle systems, -1 until registered. */
extern int D_L03_00296D74;
extern int D_L03_00296D78;
extern int D_L03_00296D7C;
extern int D_L03_00296D80;

/* Their textures. */
extern int D_L03_00350324;
extern int D_L03_00350390;
extern int D_L03_00350394;

extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int SparkSpriteNew_RegisterParticleSystem__FUi(int material);

void Explosion_RegisterSystems__Fv(void)
{
    if (D_L03_00296D74 == -1) {
        D_L03_00296D74 = SparkSpriteNew_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x17, D_L03_00350390, 0, 0, 1, 1, 0, 3, 10, 0));
    }
    if (D_L03_00296D78 == -1) {
        D_L03_00296D78 = SparkSpriteNew_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x16, D_L03_00350390, 0, 0, 1, 1, 0, 1, 10, 0));
    }
    if (D_L03_00296D7C == -1) {
        D_L03_00296D7C = SparkSpriteNew_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x16, D_L03_00350394, 0, 0, 1, 1, 0, 1, 10, 0));
    }
    if (D_L03_00296D80 == -1) {
        D_L03_00296D80 = SparkSpriteNew_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x17, D_L03_00350324, 0, 0, 1, 1, 0, 3, 10, 0));
    }
}
