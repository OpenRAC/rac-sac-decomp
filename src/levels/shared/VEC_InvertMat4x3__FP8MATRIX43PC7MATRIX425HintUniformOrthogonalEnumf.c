/* VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnumf -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inverts a scaled rigid transform into a packed 4x3 matrix: transposes the 3x3
 * part and multiplies it by the given scale (one over the squared length of a
 * row), then rotates the translation back and negates it.
 */

typedef struct {
    float m[4][4];
} MATRIX4;

typedef struct {
    float m[4][3];
} MATRIX43;

void VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnumf(MATRIX43 *out, const MATRIX4 *in, int hint, float scale)
{
    float m00 = in->m[0][0] * scale;
    float m01 = in->m[0][1] * scale;
    float m02 = in->m[0][2] * scale;
    float m10 = in->m[1][0] * scale;
    float m11 = in->m[1][1] * scale;
    float m12 = in->m[1][2] * scale;
    float m20 = in->m[2][0] * scale;
    float m21 = in->m[2][1] * scale;
    float m22 = in->m[2][2] * scale;
    float x;
    float y;
    float z;

    out->m[0][0] = m00;
    out->m[0][1] = m10;
    out->m[0][2] = m20;
    out->m[1][0] = m01;
    out->m[1][1] = m11;
    out->m[1][2] = m21;
    out->m[2][0] = m02;
    out->m[2][1] = m12;
    out->m[2][2] = m22;
    x = in->m[3][0];
    y = in->m[3][1];
    z = in->m[3][2];
    out->m[3][0] = -m00 * x - m01 * y - m02 * z;
    out->m[3][1] = -m10 * x - m11 * y - m12 * z;
    out->m[3][2] = -m20 * x - m21 * y - m22 * z;
}
