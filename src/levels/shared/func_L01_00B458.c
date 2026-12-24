/* func_L01_00B458 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the angle of the vector between the first and the third row of the
 * matrix, both taken with the opposite sign.
 *
 * Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/levels/shared/LEVEL_01_0024C0.c
 */

extern float atan2f(float a, float b);

float func_L01_00B458(float *a0, float *a1)
{
    float *r = a1 + 6;
    float d0 = a0[0] * a1[0] + a0[1] * a1[1] + a0[2] * a1[2];
    float d1 = a0[0] * r[0] + a0[1] * r[1] + a0[2] * r[2];

    return atan2f(-d1, -d0);
}
