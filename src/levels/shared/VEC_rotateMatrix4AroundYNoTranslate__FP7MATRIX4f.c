/* Apply a rotation to the matrix's orientation. */

struct Matrix4;

struct Matrix3 {
    float values[12];
};

extern void VEC_ConstructRotYMat3__FP7MATRIX3f(struct Matrix3 *rotation, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(
    struct Matrix4 *output, const struct Matrix4 *input, const struct Matrix3 *rotation);

void VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(struct Matrix4 *matrix, float angle)
{
    struct Matrix3 rotation;

    VEC_ConstructRotYMat3__FP7MATRIX3f(&rotation, angle);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(matrix, matrix, &rotation);
}
