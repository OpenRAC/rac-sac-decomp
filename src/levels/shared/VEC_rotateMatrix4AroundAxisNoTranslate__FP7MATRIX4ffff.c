/* Apply a rotation to the matrix's orientation. */

struct Matrix4;

struct Matrix3 {
    float values[12];
};

extern void VEC_ConstructRotAxisMat3__FP7MATRIX3ffff(struct Matrix3 *rotation, float x, float y, float z, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(
    struct Matrix4 *output, const struct Matrix4 *input, const struct Matrix3 *rotation);

void VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(struct Matrix4 *matrix, float x, float y, float z, float angle)
{
    struct Matrix3 rotation;

    VEC_ConstructRotAxisMat3__FP7MATRIX3ffff(&rotation, x, y, z, angle);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(matrix, matrix, &rotation);
}
