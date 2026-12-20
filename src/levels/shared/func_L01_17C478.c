/* func_L01_17C478 -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the rotation about the normal of the vector and the other vector,
 * then rotates the vector by that matrix into the output.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_048818.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float f[4];
} Vec4;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    float v[4];
} Vector;

extern float sqrtf(float value);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(Matrix *out, float x, float y, float z, float angle);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(Vec4 *out, Matrix *matrix, Vector *vector);

void func_L01_17C478(Vec4 *out, Vector *vector, const Vec3 *other, float angle)
{
    Matrix rotation;
    Vec3 axis;
    float length_squared;

    axis.x = vector->v[1] * other->z - vector->v[2] * other->y;
    axis.y = vector->v[2] * other->x - vector->v[0] * other->z;
    axis.z = vector->v[0] * other->y - vector->v[1] * other->x;
    length_squared = axis.x * axis.x + axis.y * axis.y + axis.z * axis.z;
    if (length_squared < 9.5367431640625e-7f)
        goto axis_ready;
    {
        float inverse_length = 1.0f / sqrtf(length_squared);
        axis.x *= inverse_length;
        axis.y *= inverse_length;
        axis.z *= inverse_length;
    }
axis_ready:
    VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(&rotation, axis.x, axis.y, axis.z, angle);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(out, &rotation, vector);
}
