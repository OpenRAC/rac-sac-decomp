/* VEC_TransposeMat4__FP7MATRIX4PC7MATRIX4 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the transpose of a 4x4 float matrix to the output matrix.
 */

typedef struct MATRIX4 {
    float elements[16];
} MATRIX4;

void VEC_TransposeMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *dst, const MATRIX4 *src)
{
    float *d = dst->elements;
    const float *s = src->elements;
    float m00 = s[0];
    float m01 = s[1];
    float m02 = s[2];
    float m03 = s[3];
    float m10 = s[4];
    float m11 = s[5];
    float m12 = s[6];
    float m13 = s[7];
    float m20 = s[8];
    float m21 = s[9];
    float m22 = s[10];
    float m23 = s[11];
    float m30 = s[12];
    float m31 = s[13];
    float m32 = s[14];
    float m33 = s[15];

    d[0] = m00;
    d[1] = m10;
    d[2] = m20;
    d[3] = m30;
    d[4] = m01;
    d[5] = m11;
    d[6] = m21;
    d[7] = m31;
    d[8] = m02;
    d[9] = m12;
    d[10] = m22;
    d[11] = m32;
    d[12] = m03;
    d[13] = m13;
    d[14] = m23;
    d[15] = m33;
}
