/* VEC_InvertMat3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks that the source matrix is orthonormal (the result is not used),
 * then writes the transpose of its 3x3 part into the top left of the
 * output matrix and copies the last diagonal entry.
 */

extern void VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(const float *a, const float *b, const float *c);

void VEC_InvertMat3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(float *out, const float *src)
{
    float s0;
    float s1;
    float s2;
    float s4;
    float s5;
    float s6;
    float s8;
    float s9;
    float s10;

    VEC_IsMatrixOrthonormalInternal__FPC4VEC3N20(src, src + 4, src + 8);
    s0 = src[0];
    s1 = src[1];
    s2 = src[2];
    s4 = src[4];
    s5 = src[5];
    s6 = src[6];
    s8 = src[8];
    s9 = src[9];
    s10 = src[10];
    out[0] = s0;
    out[1] = s4;
    out[2] = s8;
    out[4] = s1;
    out[5] = s5;
    out[6] = s9;
    out[8] = s2;
    out[9] = s6;
    out[10] = s10;
}
