/* ExpatGondola_LandOnGondola__FP4MobyT0 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the enemy on the floor of a gondola and remembers the gondola, its
 * matrix and the enemy's matrix relative to it.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX43 {
    float row[4][3];
} MATRIX43;

typedef struct Moby Moby;

typedef struct ExpatGondolaContent {
    char pad_00[0xF0];
    Moby *gondola;                  /* 0x0F0 */
    MATRIX43 gondolaMatrix;         /* 0x0F4 */
    MATRIX43 localMatrix;           /* 0x124 */
} ExpatGondolaContent;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    ExpatGondolaContent *content;   /* 0x58 */
};

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *dst, const MATRIX4 *src);
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *dst,
    const MATRIX4 *src, int hint);
extern void MatrixMul__FP8MATRIX43PC7MATRIX4T1(MATRIX43 *dst, const MATRIX4 *a, const MATRIX4 *b);

void ExpatGondola_LandOnGondola__FP4MobyT0(Moby *self, Moby *gondola)
{
    ExpatGondolaContent *content = self->content;
    MATRIX4 inverse;

    content->gondola = gondola;
    GU_ClampToFloor__FP4VEC3fPfb(&self->matrix.row[3], 1.0f, 0, 1);
    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&content->gondolaMatrix, &content->gondola->matrix);
    VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(&inverse,
        &content->gondola->matrix, 0);
    MatrixMul__FP8MATRIX43PC7MATRIX4T1(&content->localMatrix, &self->matrix, &inverse);
}
