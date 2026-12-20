/* ExpatShared_SetTargetAim__FP4MobyP4QUATP4VEC3 -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the unit direction from the fire shoulder to a target (when they
 * are apart) and builds the desired aim quaternion from it.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1007F0.c.
 */
extern void *ExpatShared_GetFireShoulderInfo__Fv(void);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(float *out, void *a, void *b);
extern void MobyUtil_GetDesiredAimQuatLeft__FP4QUATPC7MATRIX4PC4VEC3T2(void *q, float *m, float *dir, float *v);
extern float sqrtf(float x);

void ExpatShared_SetTargetAim__FP4MobyP4QUATP4VEC3(void *moby, void *q, float *target)
{
    float m[16];
    float d[3];
    float l;
    float inv;

    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(m, ExpatShared_GetFireShoulderInfo__Fv(), moby);
    d[0] = target[0] - m[12];
    d[1] = target[1] - m[13];
    d[2] = target[2] - m[14];
    l = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (!(l < 9.5367431640625e-7f)) {
        inv = 1.0f / sqrtf(l);
        d[0] = d[0] * inv;
        d[1] = d[1] * inv;
        d[2] = d[2] * inv;
    }
    MobyUtil_GetDesiredAimQuatLeft__FP4QUATPC7MATRIX4PC4VEC3T2(q, m, d,
        (float *)((char *)ExpatShared_GetFireShoulderInfo__Fv() + 0x40));
}
