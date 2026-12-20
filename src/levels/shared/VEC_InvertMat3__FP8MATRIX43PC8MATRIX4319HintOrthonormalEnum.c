/* VEC_InvertMat3__FP8MATRIX43PC8MATRIX4319HintOrthonormalEnum -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks that the source matrix is orthonormal (the result is not used),
 * then writes the transpose of the packed 3x3 matrix into the output.
 */

extern void VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(const float *a, const float *b, const float *c);

void VEC_InvertMat3__FP8MATRIX43PC8MATRIX4319HintOrthonormalEnum(float *out, const float *src)
{
    float s0;
    float s1;
    float s2;
    float s3;
    float s4;
    float s5;
    float s6;
    float s7;
    float s8;

    VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(src, src + 3, src + 6);
    s0 = src[0];
    s1 = src[1];
    s2 = src[2];
    s3 = src[3];
    s4 = src[4];
    s5 = src[5];
    s6 = src[6];
    s7 = src[7];
    s8 = src[8];
    out[0] = s0;
    out[1] = s3;
    out[2] = s6;
    out[3] = s1;
    out[4] = s4;
    out[5] = s7;
    out[6] = s2;
    out[7] = s5;
    out[8] = s8;
}
