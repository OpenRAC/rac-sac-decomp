/* Quat_AngleDiff__FPC4QUATT0 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Angle between two quaternions: twice the arc cosine of their dot product,
 * clamped to [-1, 1].
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} QUAT;

extern float acosf(float);

static inline const float *Clamp(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo)
        return lo;
    if (*hi < *v)
        return hi;
    return v;
}

float Quat_AngleDiff__FPC4QUATT0(const QUAT *a, const QUAT *b)
{
    float d;
    float lo;
    float hi;

    d = a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
    lo = -1.0f;
    hi = 1.0f;
    return acosf(*Clamp(&d, &lo, &hi)) * 2.0f;
}
