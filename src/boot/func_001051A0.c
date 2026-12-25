/* func_001051A0 -- 440 bytes.
 *
 * Spherical interpolation between two quaternions: the first is sign-flipped
 * when the dot product is negative, then blended with sine weights (or
 * linear weights when the angle is tiny). The retail code also stores the
 * unit quaternion in the work copy first, which is always overwritten.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Quat_Slerp__FP4QUATPC4QUATT1f.c.
 */

typedef struct { float x, y, z, w; } QUAT;

extern float func_0017AC18(float);   /* acosf */

static __inline__ void quatIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

extern float func_0017AAA0(float);   /* sinf */

void func_001051A0(QUAT *out, const QUAT *a, const QUAT *b, float t)
{
    QUAT q;
    float dot;
    float c0, c1;

    quatIdentity(&q);
    dot = a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;

    if (dot < 0.0f) {
        q.x = -a->x;
        q.y = -a->y;
        q.z = -a->z;
        q.w = -a->w;
        dot = -dot;
    } else {
        q.x = a->x;
        q.y = a->y;
        q.z = a->z;
        q.w = a->w;
    }
    if (0.0001f < 1.0f - dot) {
        float theta = func_0017AC18(dot);
        float s = func_0017AAA0(theta);
        c0 = func_0017AAA0((1.0f - t) * theta) / s;
        c1 = func_0017AAA0(t * theta) / s;
    } else {
        c0 = 1.0f - t;
        c1 = t;
    }
    out->x = c0 * q.x + c1 * b->x;
    out->y = c0 * q.y + c1 * b->y;
    out->z = c0 * q.z + c1 * b->z;
    out->w = c0 * q.w + c1 * b->w;
}
