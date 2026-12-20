/* VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX418HintInvertibleEnum -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inverts the 3x3 part of a 4x4 transform and rebuilds its translation column
 * from the inverse. The hint argument is not read.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_15_0EB490.c.
 */
void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX418HintInvertibleEnum(float *out, float *m, int hint)
{
    float m00, m01, m02;
    float m10, m11, m12;
    float m20, m21, m22;
    float a, b, c, d, e, f, g, h, i;
    float det, inv;
    float t0, t1, t2;

    m00 = m[0];
    m01 = m[1];
    m02 = m[2];
    m10 = m[4];
    m11 = m[5];
    m12 = m[6];
    m20 = m[8];
    m21 = m[9];
    m22 = m[10];
    a = m22 * m11 - m12 * m21;
    c = m02 * m21 - m22 * m01;
    b = m12 * m01 - m02 * m11;
    e = m12 * m20 - m22 * m10;
    f = m22 * m00 - m02 * m20;
    g = m02 * m10 - m12 * m00;
    h = m10 * m21 - m20 * m11;
    i = m20 * m01 - m00 * m21;
    d = m00 * m11 - m10 * m01;
    det = m00 * a + m10 * c + m20 * b;
    inv = 1.0f / det;
    out[0] = a * inv;
    out[1] = c * inv;
    out[2] = b * inv;
    out[4] = e * inv;
    out[5] = f * inv;
    out[6] = g * inv;
    out[8] = h * inv;
    out[9] = i * inv;
    out[10] = d * inv;
    t0 = m[12];
    t1 = m[13];
    t2 = m[14];
    out[12] = -out[0] * t0 - out[4] * t1 - out[8] * t2;
    out[13] = -out[1] * t0 - out[5] * t1 - out[9] * t2;
    out[14] = -out[2] * t0 - out[6] * t1 - out[10] * t2;
}
