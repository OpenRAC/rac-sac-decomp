/* VEC_MulInvertMat4x3Vec3__FP4VEC3PC8MATRIX43PC4VEC318HintInvertibleEnum -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Transforms a point by the inverse of an affine matrix: subtracts the translation
 * and multiplies by the adjugate of the 3x3 part over its determinant.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VEC_InvertMat3__FP8MATRIX43PC8MATRIX4318HintInvertibleEnum.c.
 */

static __inline__ void Sub3(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

void VEC_MulInvertMat4x3Vec3__FP4VEC3PC8MATRIX43PC4VEC318HintInvertibleEnum(float *out, const float *m, const float *v, int hint)
{
    float p[3];
    float a, b, c, d, e, f, g, h, i;
    float c0, c1, c2, c3, c4, c5, c6, c7, c8;
    float det, inv;
    float x, y, z;

    Sub3(p, v, m + 9);
    a = m[0];
    b = m[1];
    c = m[2];
    d = m[3];
    e = m[4];
    f = m[5];
    g = m[6];
    h = m[7];
    i = m[8];
    c0 = i * e - f * h;
    c1 = c * h - i * b;
    c2 = f * b - c * e;
    c3 = f * g - i * d;
    c4 = i * a - c * g;
    c5 = c * d - f * a;
    c6 = d * h - g * e;
    c7 = g * b - a * h;
    c8 = a * e - d * b;
    det = a * c0 + d * c1 + g * c2;
    inv = 1.0f / det;
    x = (p[0] * c0 + p[1] * c3 + p[2] * c6) * inv;
    y = (p[0] * c1 + p[1] * c4 + p[2] * c7) * inv;
    z = (p[0] * c2 + p[1] * c5 + p[2] * c8) * inv;
    out[0] = x;
    out[1] = y;
    out[2] = z;
}
