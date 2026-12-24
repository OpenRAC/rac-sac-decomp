/* Quat_ConvertToAngleAxis__FPfP4VEC3PC4QUAT -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Splits a unit quaternion into a rotation angle and its axis. The axis is left
 * unscaled when the angle is close to zero.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;

extern float acosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo)
        return lo;
    if (*hi < *v)
        return hi;
    return v;
}

void Quat_ConvertToAngleAxis__FPfP4VEC3PC4QUAT(float *angle, VEC3 *axis, const QUAT *q)
{
    float lo = -1.0f;
    float hi = 1.0f;
    float w = *Clamp(&q->w, &lo, &hi);
    float s;

    *angle = acosf(w) * 2.0f;
    s = sqrtf(1.0f - w * w);
    if (fabsf(s) < 0.0005f)
        s = 1.0f;
    axis->x = q->x / s;
    axis->y = q->y / s;
    axis->z = q->z / s;
}
