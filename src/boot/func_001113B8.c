/* func_001113B8 -- 524 bytes.
 *
 * A function of the boot executable at 0x001113B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads four rows of three floats and an axis vector, and multiplies each row
 * by the identity plus (factor - 1) times the outer product of the axis with
 * itself. The twelve results are written to the output matrix, so vectors are
 * scaled by the factor along the axis. All inputs are read before the first
 * write, so output and input may be the same matrix. The third argument is
 * not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_04_1353A0.c.
 */

void func_001113B8(float *out, float *m, int unused, float *axis, float c)
{
    float m0, m1, m2, m3, m4, m5, m6, m7, m8, m9, m10, m11;
    float k;
    float ax;
    float ay;
    float az;
    float kx;
    float ky;
    float kz;
    float s00;
    float s01;
    float s02;
    float s11;
    float s12;
    float s22;

    k = c - 1.0f;
    m0 = m[0];
    m1 = m[1];
    m2 = m[2];
    m3 = m[3];
    m4 = m[4];
    m5 = m[5];
    m6 = m[6];
    m7 = m[7];
    m8 = m[8];
    m9 = m[9];
    m10 = m[10];
    m11 = m[11];

    ax = axis[0];
    ay = axis[1];
    az = axis[2];
    kx = k * ax;
    ky = k * ay;
    kz = k * az;
    s01 = kx * ay;
    s00 = kx * ax + 1.0f;
    s11 = ky * ay + 1.0f;
    s02 = kx * az;
    s12 = ky * az;
    s22 = kz * az + 1.0f;
    out[0] = m0 * s00 + m1 * s01 + m2 * s02;
    out[1] = m0 * s01 + m1 * s11 + m2 * s12;
    out[2] = m0 * s02 + m1 * s12 + m2 * s22;
    out[3] = m3 * s00 + m4 * s01 + m5 * s02;
    out[4] = m3 * s01 + m4 * s11 + m5 * s12;
    out[5] = m3 * s02 + m4 * s12 + m5 * s22;
    out[6] = m6 * s00 + m7 * s01 + m8 * s02;
    out[7] = m6 * s01 + m7 * s11 + m8 * s12;
    out[8] = m6 * s02 + m7 * s12 + m8 * s22;
    out[9] = m9 * s00 + m10 * s01 + m11 * s02;
    out[10] = m9 * s01 + m10 * s11 + m11 * s12;
    out[11] = m9 * s02 + m10 * s12 + m11 * s22;
}
