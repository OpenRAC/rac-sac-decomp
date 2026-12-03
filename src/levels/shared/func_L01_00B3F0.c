/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/levels/shared/LEVEL_01_002458.c
 */

/* LEVEL_01:0x002458 -- multiplies the record's first column by two vectors
   of the argument vector and calls atan2f with the two results. */
extern float atan2f(float f12, float f13);

void func_L01_00B3F0(float *m, float *v)
{
    float *w = &v[6];
    float r0 = m[0] * v[0] + m[1] * v[1] + m[2] * v[2];
    float r1 = m[0] * w[0] + m[1] * w[1] + m[2] * w[2];

    atan2f(r1, r0);
}
