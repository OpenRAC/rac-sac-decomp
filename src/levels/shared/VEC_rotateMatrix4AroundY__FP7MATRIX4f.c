/* VEC_rotateMatrix4AroundY__FP7MATRIX4f -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a rotation about the Y axis and applies it to the matrix in place.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VEC_rotateMatrix4AroundXNoTranslate__FP7MATRIX4f.c.
 */

struct Matrix4 {
    float values[16];
};

extern void VEC_ConstructRotYMat4__FP7MATRIX4f(struct Matrix4 *rotation, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(
    struct Matrix4 *output, const struct Matrix4 *a, const struct Matrix4 *b);

void VEC_rotateMatrix4AroundY__FP7MATRIX4f(struct Matrix4 *matrix, float angle)
{
    struct Matrix4 rotation;

    VEC_ConstructRotYMat4__FP7MATRIX4f(&rotation, angle);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(matrix, matrix, &rotation);
}
