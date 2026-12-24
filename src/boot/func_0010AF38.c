/* func_0010AF38 -- 260 bytes.
 *
 * A function of the boot executable at 0x0010AF38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes the inverse of a 3 by 3 matrix, stored as nine floats, as the
 * adjugate divided by the determinant. A zero determinant is not checked. The
 * third argument is not read; the level function with the same instructions
 * declares it as a hint about the matrix.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0EB260.c.
 */

void func_0010AF38(float *out, float *m, int unused)
{
    float a, b, c, d, e, f, g, h, i;
    float c0, c1, c2, o3, o4, o5, o6, o7, o8, det, inv;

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
    o3 = f * g - i * d;
    o4 = i * a - c * g;
    o5 = c * d - f * a;
    o6 = d * h - g * e;
    o7 = g * b - a * h;
    o8 = a * e - d * b;
    det = a * c0 + d * c1 + g * c2;
    inv = 1.0f / det;
    out[0] = c0 * inv;
    out[1] = c1 * inv;
    out[2] = c2 * inv;
    out[3] = o3 * inv;
    out[4] = o4 * inv;
    out[5] = o5 * inv;
    out[6] = o6 * inv;
    out[7] = o7 * inv;
    out[8] = o8 * inv;
}
