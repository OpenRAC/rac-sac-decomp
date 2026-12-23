/* Init__12AnimatedFire -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the draw material of the fire effect from its texture and keeps
 * the handle.
 */

typedef struct AnimatedFire {
    char pad_000[0x410];
    unsigned int material;          /* 0x410 */
} AnimatedFire;

extern int D_L30_00313230;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

void Init__12AnimatedFire(AnimatedFire *self)
{
    self->material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x17, D_L30_00313230, 0, 1, 0, 1, 0, 3, 6, 0);
}
