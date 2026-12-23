/* MatrixMul__FP8MATRIX43PC8MATRIX4317MatrixOpScaleEnumPC4VEC3f -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a matrix by a scale of a given factor along any axis. The three
 * axes and the translation of the matrix are all scaled.
 *
 * Adapted from rac-sac-decomp src/levels/shared/MatrixMul__FP8MATRIX43PC8MATRIX4322MatrixOpRotateAxisEnumfffff.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

void MatrixMul__FP8MATRIX43PC8MATRIX4317MatrixOpScaleEnumPC4VEC3f(MATRIX43 *out, const MATRIX43 *m, int op, const VEC3 *axis, float scale)
{
    float t = scale - 1.0f;
    float x = axis->x;
    float y = axis->y;
    float z = axis->z;
    float tx = t * x;
    float ty = t * y;
    float tz = t * z;
    float r00 = tx * x + 1.0f;
    float r01 = tx * y;
    float r02 = tx * z;
    float r11 = ty * y + 1.0f;
    float r12 = ty * z;
    float r22 = tz * z + 1.0f;
    float m00 = m->m[0][0];
    float m01 = m->m[0][1];
    float m02 = m->m[0][2];
    float m10 = m->m[1][0];
    float m11 = m->m[1][1];
    float m12 = m->m[1][2];
    float m20 = m->m[2][0];
    float m21 = m->m[2][1];
    float m22 = m->m[2][2];
    float m30 = m->m[3][0];
    float m31 = m->m[3][1];
    float m32 = m->m[3][2];

    out->m[0][0] = m00 * r00 + m01 * r01 + m02 * r02;
    out->m[0][1] = m00 * r01 + m01 * r11 + m02 * r12;
    out->m[0][2] = m00 * r02 + m01 * r12 + m02 * r22;
    out->m[1][0] = m10 * r00 + m11 * r01 + m12 * r02;
    out->m[1][1] = m10 * r01 + m11 * r11 + m12 * r12;
    out->m[1][2] = m10 * r02 + m11 * r12 + m12 * r22;
    out->m[2][0] = m20 * r00 + m21 * r01 + m22 * r02;
    out->m[2][1] = m20 * r01 + m21 * r11 + m22 * r12;
    out->m[2][2] = m20 * r02 + m21 * r12 + m22 * r22;
    out->m[3][0] = m30 * r00 + m31 * r01 + m32 * r02;
    out->m[3][1] = m30 * r01 + m31 * r11 + m32 * r12;
    out->m[3][2] = m30 * r02 + m31 * r12 + m32 * r22;
}
