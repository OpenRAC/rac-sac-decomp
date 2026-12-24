/* Level08TurretBullet_InitType__FP8MobyType -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the bullet's spark particle system, once.
 */

struct MobyType;

extern signed char D_L22_0027D12C;
extern int D_L22_00337598;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);

void Level08TurretBullet_InitType__FP8MobyType(struct MobyType *type)
{
    if (D_L22_0027D12C == -1) {
        D_L22_0027D12C = STREAK_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x12, D_L22_00337598, 0, 0, 1, 1, 0, 3, 10, 0));
    }
}
