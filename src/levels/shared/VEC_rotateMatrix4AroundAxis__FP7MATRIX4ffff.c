/* VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a rotation matrix about the given axis and applies it to the
 * matrix's orientation.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VEC_rotateMatrix4AroundXNoTranslate__FP7MATRIX4f.c.
 */

typedef struct Matrix4 {
    float values[16];
} Matrix4;

extern void VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(Matrix4 *rotation, float x, float y, float z, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(Matrix4 *output, const Matrix4 *input, const Matrix4 *other);

void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(Matrix4 *matrix, float x, float y, float z, float angle)
{
    Matrix4 rotation;

    VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(&rotation, x, y, z, angle);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(matrix, matrix, &rotation);
}
