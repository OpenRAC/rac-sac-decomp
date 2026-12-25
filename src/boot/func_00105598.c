/* func_00105598 -- 300 bytes.
 *
 * Splits a unit quaternion into a rotation angle and its axis. The axis is left
 * unscaled when the angle is close to zero.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Quat_ConvertToAngleAxis__FPfP4VEC3PC4QUAT.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;

extern float func_0017AC18(float x);   /* acosf */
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

void func_00105598(float *angle, VEC3 *axis, const QUAT *q)
{
    float lo = -1.0f;
    float hi = 1.0f;
    float w = *Clamp(&q->w, &lo, &hi);
    float s;

    *angle = func_0017AC18(w) * 2.0f;
    s = sqrtf(1.0f - w * w);
    if (fabsf(s) < 0.0005f)
        s = 1.0f;
    axis->x = q->x / s;
    axis->y = q->y / s;
    axis->z = q->z / s;
}
