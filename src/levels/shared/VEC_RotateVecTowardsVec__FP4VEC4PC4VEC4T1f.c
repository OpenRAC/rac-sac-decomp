/* VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the axis from the cross product of a vector and a second vector,
 * normalises it when it is not degenerate, and rotates the vector about that
 * axis by the given angle into the output.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_048818.c.
 */

struct VEC4 {
    float f[4];
};

struct MATRIX4 {
    float m[16];
};

struct Vec3 {
    float x, y, z;
};

extern float sqrtf(float value);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(struct MATRIX4 *m, float x, float y, float z, float angle);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(struct VEC4 *out, const struct MATRIX4 *m, const struct VEC4 *v);

void VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(struct VEC4 *out, const struct VEC4 *vector,
                                               struct VEC4 *other, float angle)
{
    struct MATRIX4 rotation;
    struct Vec3 axis;
    float length_squared;

    axis.x = vector->f[1] * other->f[2] - vector->f[2] * other->f[1];
    axis.y = vector->f[2] * other->f[0] - vector->f[0] * other->f[2];
    axis.z = vector->f[0] * other->f[1] - vector->f[1] * other->f[0];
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
