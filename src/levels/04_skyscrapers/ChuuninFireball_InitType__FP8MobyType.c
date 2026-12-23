/* ChuuninFireball_InitType__FP8MobyType -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the material, the particle system and the firecracker of the fireball,
 * and has its mobys tracked as projectiles.
 */

typedef struct MobyType MobyType;

extern int D_L04_00345FE4;          /* fireball texture */
extern int D_L04_00289040;          /* spin whip particle system */

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern unsigned int ChuuninFireball_RegisterSpinWhipSystem__FUi(unsigned int material);
extern void PROJECTILE_TrackMobyType__FP8MobyType(MobyType *type);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);

void ChuuninFireball_InitType__FP8MobyType(MobyType *type)
{
    D_L04_00289040 = ChuuninFireball_RegisterSpinWhipSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, D_L04_00345FE4, 0, 1, 1, 1, 0, 3, 6, 0));
    PROJECTILE_TrackMobyType__FP8MobyType(type);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(35);
}
