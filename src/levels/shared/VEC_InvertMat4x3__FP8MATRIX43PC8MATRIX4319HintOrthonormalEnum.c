/* VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4319HintOrthonormalEnum -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks that the source matrix is orthonormal (the result is not used),
 * then writes the inverse of the packed rotation-plus-translation matrix:
 * the transposed 3x3 block and the negated rotated translation.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_126948.c.
 */

extern void VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(const float *a, const float *b, const float *c);

void VEC_InvertMat4x3__FP8MATRIX43PC8MATRIX4319HintOrthonormalEnum(float *out, const float *src, int hint)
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

    VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(src, src + 3, src + 6);
    m00 = src[0];
    m01 = src[1];
    m02 = src[2];
    m10 = src[3];
    m11 = src[4];
    m12 = src[5];
    m20 = src[6];
    m21 = src[7];
    m22 = src[8];
    out[0] = m00;
    out[1] = m10;
    out[2] = m20;
    out[3] = m01;
    out[4] = m11;
    out[5] = m21;
    out[6] = m02;
    out[7] = m12;
    out[8] = m22;
    t0 = src[9];
    t1 = src[10];
    t2 = src[11];
    out[9] = (-m00 * t0 - m01 * t1) - m02 * t2;
    out[10] = (-m10 * t0 - m11 * t1) - m12 * t2;
    out[11] = (-m20 * t0 - m21 * t1) - m22 * t2;
}
