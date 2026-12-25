/* VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX425HintUniformOrthogonalEnumf -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inverts a scaled rigid 4x3 transform with a known scale: the 3x3 part is
 * transposed and multiplied by the given factor, and the translation is
 * rotated back and negated. The hint is not used.
 */

void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX425HintUniformOrthogonalEnumf(float *out, float *in, int hint, float scale)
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
    float x;
    float y;
    float z;

    out[0] = m00;
    out[1] = m10;
    out[2] = m20;
    out[4] = m01;
    out[5] = m11;
    out[6] = m21;
    out[8] = m02;
    out[9] = m12;
    out[10] = m22;
    x = in[12];
    y = in[13];
    z = in[14];
    out[12] = -m00 * x - m01 * y - m02 * z;
    out[13] = -m10 * x - m11 * y - m12 * z;
    out[14] = -m20 * x - m21 * y - m22 * z;
}
