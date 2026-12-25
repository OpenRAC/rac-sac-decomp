/* VEC_InvertMat3__FP8MATRIX43PC8MATRIX4325HintUniformOrthogonalEnumf -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inverts a 3x3 matrix whose axes are orthogonal and have the same length: writes
 * the transpose multiplied by the given scale, the inverse of the squared length.
 */

void VEC_InvertMat3__FP8MATRIX43PC8MATRIX4325HintUniformOrthogonalEnumf(float *out, const float *in, int hint, float scale)
{
    float m00 = in[0] * scale;
    float m01 = in[1] * scale;
    float m02 = in[2] * scale;
    float m10 = in[3] * scale;
    float m11 = in[4] * scale;
    float m12 = in[5] * scale;
    float m20 = in[6] * scale;
    float m21 = in[7] * scale;
    float m22 = in[8] * scale;

    out[0] = m00;
    out[1] = m10;
    out[2] = m20;
    out[3] = m01;
    out[4] = m11;
    out[5] = m21;
    out[6] = m02;
    out[7] = m12;
    out[8] = m22;
}
