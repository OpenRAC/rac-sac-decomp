/* VEC_InvertMat3__FP7MATRIX4PC7MATRIX425HintUniformOrthogonalEnumf -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inverts a 3x3 matrix whose axes are orthogonal and have the same length: writes
 * the transpose multiplied by the given scale, the inverse of the squared length.
 */

void VEC_InvertMat3__FP7MATRIX4PC7MATRIX425HintUniformOrthogonalEnumf(float *out, const float *in, int hint, float scale)
{
    float m00 = in[0] * scale;
    float m01 = in[1] * scale;
    float m02 = in[2] * scale;
    float m10 = in[4] * scale;
    float m11 = in[5] * scale;
    float m12 = in[6] * scale;
    float m20 = in[8] * scale;
    float m21 = in[9] * scale;
    float m22 = in[10] * scale;

    out[0] = m00;
    out[1] = m10;
    out[2] = m20;
    out[4] = m01;
    out[5] = m11;
    out[6] = m21;
    out[8] = m02;
    out[9] = m12;
    out[10] = m22;
}
