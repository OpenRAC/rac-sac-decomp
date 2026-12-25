/* NightWatchmanRoot_DrawCard__FP4MobyPC7MATRIX4 -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the glow card of the flashlight at its place in the given bone.
 * The card function returns its draw object, which is dropped.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

extern const VEC3 D_L01_002AED10;
extern int D_L01_0032570C;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *m, const VEC3 *v);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w, float h, unsigned int color, int unused, float angle);

void NightWatchmanRoot_DrawCard__FP4MobyPC7MATRIX4(struct Moby *moby, const struct MATRIX4 *bone)
{
    VEC3 pos;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, bone, &D_L01_002AED10);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, moby, &pos);
    DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x12, D_L01_0032570C, 0, 1, 1, 1, 0, 1, 10, 0),
        0.3f, 0.3f, 0xFF7FFFFF, 0, 0.2f);
}
