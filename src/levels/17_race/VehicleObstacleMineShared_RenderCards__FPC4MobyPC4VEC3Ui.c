/* VehicleObstacleMineShared_RenderCards__FPC4MobyPC4VEC3Ui -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the five glowing cards of an obstacle mine, turned with the mine and placed
 * around the given position.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct MATRIX4 {
    float rows[4][4];
} MATRIX4;

typedef struct MATRIX43 {
    float rows[3][3]; /* 0x00 */
    VEC3 pos;         /* 0x24 */
} MATRIX43;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

extern int D_L17_002A778C;
extern const VEC3 D_L17_002311D8[5];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
struct DrawObj;
extern struct DrawObj *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float width, float height,
    unsigned int color, int index, float angle);

void VehicleObstacleMineShared_RenderCards__FPC4MobyPC4VEC3Ui(const Moby *moby, const VEC3 *pos, unsigned int color)
{
    unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x10, D_L17_002A778C, 0, 0, 1, 1, 0, 3, 10, 2);
    MATRIX43 matrix;
    VEC3 cardPos;
    unsigned int i;

    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&matrix, &moby->matrix);
    matrix.pos.x = pos->x;
    matrix.pos.y = pos->y;
    matrix.pos.z = pos->z;
    for (i = 0; i < 5; i++) {
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&cardPos, &matrix, &D_L17_002311D8[i]);
        DRAW_Draw2DCard__FPC4VEC3UiffUiif(&cardPos, material, 0.15f, 0.15f, color, 0, 0.2f);
    }
}
