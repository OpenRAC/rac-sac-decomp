/* Lvl03Painting_SpinSaw__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the saw linked to the painting by a fixed angle around its own
 * first axis.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Matrix3 {
    Vec4 row[3];
} Matrix3;

typedef struct Matrix4 {
    Vec4 row[4];
} Matrix4;

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct PaintingParams {
    MobyLink link_00;
    MobyLink saw; /* 0x04 */
} PaintingParams;

struct Moby {
    Matrix4 matrix;
    char pad_40[0x14];
    PaintingParams *params; /* 0x54 */
};

extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(Matrix3 *m, const Vec3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(Matrix4 *output, const Matrix4 *input, const Matrix3 *rotation);

void Lvl03Painting_SpinSaw__FP4Moby(Moby *self)
{
    Matrix3 rotation;
    Moby *saw = self->params->saw.moby;

    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (const Vec3 *)&saw->matrix.row[0], 0.2f);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&saw->matrix, &saw->matrix, &rotation);
}
