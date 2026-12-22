/* VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks that the source matrix is orthonormal (the result is not used),
 * then writes the inverse of the 4x4 rotation-plus-translation matrix:
 * the transposed 3x3 block and the negated rotated translation.
 */

typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

extern void VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(const float *a, const float *b, const float *c);

void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *dst, const MATRIX4 *source, int hint)
{
    float m00;
    float m01;
    float m02;
    float m10;
    float m11;
    float m12;
    float m20;
    float m21;
    float m22;
    float t0;
    float t1;
    float t2;
    const float *src = source->m;
    float *out = dst->m;

    VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(src, src + 4, src + 8);
    m00 = src[0];
    m01 = src[1];
    m02 = src[2];
    m10 = src[4];
    m11 = src[5];
    m12 = src[6];
    m20 = src[8];
    m21 = src[9];
    m22 = src[10];
    out[0] = m00;
    out[1] = m10;
    out[2] = m20;
    out[4] = m01;
    out[5] = m11;
    out[6] = m21;
    out[8] = m02;
    out[9] = m12;
    out[10] = m22;
    t0 = src[12];
    t1 = src[13];
    t2 = src[14];
    out[12] = (-m00 * t0 - m01 * t1) - m02 * t2;
    out[13] = (-m10 * t0 - m11 * t1) - m12 * t2;
    out[14] = (-m20 * t0 - m21 * t1) - m22 * t2;
}
