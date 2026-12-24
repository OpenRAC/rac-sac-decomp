/* func_0010CA50 -- 184 bytes.
 *
 * A function of the boot executable at 0x0010CA50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Projects a vector on the three axis rows of a 4 by 4 matrix and divides each
 * part by the squared length of the first axis, which removes a uniform scale.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0EB6D0.c.
 */

void func_0010CA50(float *out, float *m, float *v)
{
    float *r1;
    float *r2;
    float inv;
    float n2;
    float t0;
    float t1;
    float t2;

    r1 = m + 4;
    r2 = m + 8;
    n2 = m[0] * m[0] + m[1] * m[1] + m[2] * m[2];
    inv = 1.0f / n2;
    t0 = (v[0] * m[0] + v[1] * m[1] + v[2] * m[2]) * inv;
    t1 = (v[0] * r1[0] + v[1] * r1[1] + v[2] * r1[2]) * inv;
    t2 = (v[0] * r2[0] + v[1] * r2[1] + v[2] * r2[2]) * inv;
    out[0] = t0;
    out[1] = t1;
    out[2] = t2;
}
