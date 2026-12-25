/* func_00105C68 -- 160 bytes.
 *
 * A function of the boot executable at 0x00105C68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Angle between two quaternions: twice the arc cosine of their dot product,
 * clamped to [-1, 1].
 *
 * Adapted from rac-sac-decomp src/levels/shared/Quat_AngleDiff__FPC4QUATT0.c.
 */

typedef struct {
    float x, y, z, w;
} QUAT;

extern float func_0017AC18(float x); /* acosf */

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo)
        return lo;
    if (*hi < *v)
        return hi;
    return v;
}

float func_00105C68(const QUAT *a, const QUAT *b)
{
    float d;
    float lo;
    float hi;

    d = a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
    lo = -1.0f;
    hi = 1.0f;
    return func_0017AC18(*Clamp(&d, &lo, &hi)) * 2.0f;
}
