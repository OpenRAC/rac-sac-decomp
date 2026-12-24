/* func_L01_00B3F0 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the record's first column by two vectors of the argument
 * vector and returns atan2f of the two results.
 *
 * Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36,
 * src/levels/shared/LEVEL_01_002458.c.
 */

extern float atan2f(float f12, float f13);

float func_L01_00B3F0(float *m, float *v)
{
    float *w = &v[6];
    float r0 = m[0] * v[0] + m[1] * v[1] + m[2] * v[2];
    float r1 = m[0] * w[0] + m[1] * w[1] + m[2] * w[2];

    return atan2f(r1, r0);
}
