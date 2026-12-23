/* VEC_InvertMat3__FP7MATRIX3PC7MATRIX325HintUniformOrthogonalEnum -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inverts a uniformly scaled orthogonal 3x3 matrix: the transpose divided by
 * the squared length of the first row.
 */

typedef struct MATRIX3 {
    float m[3][3];
} MATRIX3;

void VEC_InvertMat3__FP7MATRIX3PC7MATRIX325HintUniformOrthogonalEnum(MATRIX3 *out, const MATRIX3 *in)
{
    float m00 = in->m[0][0];
    float m01 = in->m[0][1];
    float m02 = in->m[0][2];
    float m10 = in->m[1][0];
    float m11 = in->m[1][1];
    float m12 = in->m[1][2];
    float m20 = in->m[2][0];
    float m21 = in->m[2][1];
    float m22 = in->m[2][2];
    float s;

    s = 1.0f / (m00 * m00 + m01 * m01 + m02 * m02);

    out->m[0][0] = m00 * s;
    out->m[0][1] = m10 * s;
    out->m[0][2] = m20 * s;
    out->m[1][0] = m01 * s;
    out->m[1][1] = m11 * s;
    out->m[1][2] = m21 * s;
    out->m[2][0] = m02 * s;
    out->m[2][1] = m12 * s;
    out->m[2][2] = m22 * s;
}
