/* func_00111BB0 -- 548 bytes.
 *
 * A function of the boot executable at 0x00111BB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds the rotation matrix for a unit axis from the sine and cosine of an
 * angle and applies it to the four rows of a 4x4 matrix, writing a packed matrix
 * of twelve floats. All inputs are read before the first write. The integer
 * argument after the two matrices is not read.
 *
 * Adapted from rac-sac-decomp
 * src/levels/shared/MatrixMul__FP8MATRIX43PC7MATRIX422MatrixOpRotateAxisEnumfffff.c.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

void func_00111BB0(MATRIX43 *out, const MATRIX4 *m, int unused, float x, float y, float z, float s, float c)
{
    float t = 1.0f - c;
    float tx = t * x;
    float txz = tx * z;
    float txy = tx * y;
    float ty = t * y;
    float sx = s * x;
    float sy = s * y;
    float sz = s * z;
    float tz = t * z;
    float txx = tx * x;
    float tyz = ty * z;
    float tzz = tz * z;
    float tyy = ty * y;
    float r01 = txy + sz;
    float r02 = txz - sy;
    float r10 = txy - sz;
    float r11 = tyy + c;
    float r00 = txx + c;
    float r12 = tyz + sx;
    float r20 = txz + sy;
    float r21 = tyz - sx;
    float r22 = tzz + c;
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

    out->m[0][0] = m00 * r00 + m01 * r10 + m02 * r20;
    out->m[0][1] = m00 * r01 + m01 * r11 + m02 * r21;
    out->m[0][2] = m00 * r02 + m01 * r12 + m02 * r22;
    out->m[1][0] = m10 * r00 + m11 * r10 + m12 * r20;
    out->m[1][1] = m10 * r01 + m11 * r11 + m12 * r21;
    out->m[1][2] = m10 * r02 + m11 * r12 + m12 * r22;
    out->m[2][0] = m20 * r00 + m21 * r10 + m22 * r20;
    out->m[2][1] = m20 * r01 + m21 * r11 + m22 * r21;
    out->m[2][2] = m20 * r02 + m21 * r12 + m22 * r22;
    out->m[3][0] = m30 * r00 + m31 * r10 + m32 * r20;
    out->m[3][1] = m30 * r01 + m31 * r11 + m32 * r21;
    out->m[3][2] = m30 * r02 + m31 * r12 + m32 * r22;
}
