/* func_0010C190 -- 208 bytes.
 *
 * A function of the boot executable at 0x0010C190; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Transposes the three axis rows of a matrix packed in 12 floats, multiplies
 * them by a factor given by the caller, and writes as the origin row the
 * negated origin transformed by the result. This is the inverse when the axes
 * are orthogonal with one uniform scale and the factor is 1 divided by the
 * square of that scale.
 */

void func_0010C190(float *out, float *m, float s)
{
    float m00 = m[0];
    float m01 = m[1];
    float m02 = m[2];
    float m10 = m[3];
    float m11 = m[4];
    float m12 = m[5];
    float m20 = m[6];
    float m21 = m[7];
    float m22 = m[8];

    out[0] = m00 * s;
    out[1] = m10 * s;
    out[2] = m20 * s;
    out[3] = m01 * s;
    out[4] = m11 * s;
    out[5] = m21 * s;
    out[6] = m02 * s;
    out[7] = m12 * s;
    out[8] = m22 * s;
    {
        float x0 = -out[0];
        float x1 = -out[1];
        float x2 = -out[2];
        float t0 = m[9];
        float t1 = m[10];
        float t2 = m[11];
        out[9] = x0 * t0 - out[3] * t1 - out[6] * t2;
        out[10] = x1 * t0 - out[4] * t1 - out[7] * t2;
        out[11] = x2 * t0 - out[5] * t1 - out[8] * t2;
    }
}
