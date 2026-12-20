/* GU_DamageTarget__FPC7MATRIX4Uifff -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests whether the object faces the reference point: the vector from the
 * object (+0x30) to the point must be within the height band and the squared
 * planar distance within the limit, and its planar direction must have a dot
 * product with the object's facing (+0x20) of at least the threshold.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_014478.c.
 */
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int, float *);
extern float sqrtf(float);
extern float fabsf(float);

static __inline__ void Sub3(float *d, float *a)
{
    d[0] = d[0] - a[0];
    d[1] = d[1] - a[1];
    d[2] = d[2] - a[2];
}

static __inline__ void Scale3(float *d, float s)
{
    d[0] = d[0] * s;
    d[1] = d[1] * s;
    d[2] = d[2] * s;
}

static __inline__ float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

int GU_DamageTarget__FPC7MATRIX4Uifff(char *object, unsigned int target, float height, float limit2, float threshold)
{
    float v[4];
    float d2;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(target, v);
    Sub3(v, (float *)(object + 0x30));
    if (height < fabsf(v[1]) || (d2 = v[0] * v[0] + v[2] * v[2], limit2 < d2)) {
        return 0;
    }
    v[1] = 0.0f;
    Scale3(v, 1.0f / sqrtf(d2));
    return threshold <= Dot3(v, (float *)(object + 0x20));
}
