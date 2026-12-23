/* GetTriangleFromParabola__FP4VEC3T0PC4VEC3N22f -- 1060 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the triangle that encloses a ballistic arc: its end point and the point where the
 * tangents at both ends meet. A straight path yields its turning point instead, if any.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    VEC3 right;                     /* 0x00 */
    float rightW;                   /* 0x0C */
    VEC3 up;                        /* 0x10 */
    float upW;                      /* 0x1C */
    VEC3 forward;                   /* 0x20 */
    float forwardW;                 /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    float posW;                     /* 0x3C */
} MATRIX4;

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulInvertMat4x3Vec3__FP4VEC3PC7MATRIX4PC4VEC319HintOrthonormalEnum(
    VEC3 *out, const MATRIX4 *m, const VEC3 *v, int hint);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX4PC4VEC319HintOrthonormalEnum(
    VEC3 *out, const MATRIX4 *m, const VEC3 *v, int hint);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void CopyVector(VEC3 *to, const VEC3 *from)
{
    Set(to, from->x, from->y, from->z);
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Set(out, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    Set(out, scale * v->x, scale * v->y, scale * v->z);
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float length = sqrtf(Dot(v, v));

    Scale(out, v, 1.0f / length);
}

/* Fails on a vector that is too short to have a direction. */
static __inline__ int TryNormalize(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = Dot(v, v);
    float length;

    if (lengthSquared < 0.00000095367432f)
        return 0;
    length = sqrtf(lengthSquared);
    Scale(out, v, 1.0f / length);
    return 1;
}

void GetTriangleFromParabola__FP4VEC3T0PC4VEC3N22f(VEC3 *apex, VEC3 *end, const VEC3 *start,
                                                   const VEC3 *velocity, const VEC3 *gravity,
                                                   float time)
{
    VEC3 last;
    VEC3 lastVelocity;
    VEC3 normal;
    MATRIX4 frame;
    float half = 0.5f * time * time;
    float sx = start->x, sy = start->y, sz = start->z;
    float vx = velocity->x, vy = velocity->y, vz = velocity->z;
    float gx = gravity->x, gy = gravity->y, gz = gravity->z;

    Set(&last, sx + vx * time + gx * half, sy + vy * time + gy * half, sz + vz * time + gz * half);
    Set(&lastVelocity, vx + gx * time, vy + gy * time, vz + gz * time);
    Cross(&normal, velocity, &lastVelocity);
    if ((unsigned char)TryNormalize(&frame.forward, &normal)) {
        VEC3 localEnd;
        VEC3 localVelocity;
        VEC3 localApex;
        float t;

        Normalize(&frame.right, velocity);
        Cross(&frame.up, &frame.forward, &frame.right);
        CopyVector(&frame.pos, start);
        VEC_MulInvertMat4x3Vec3__FP4VEC3PC7MATRIX4PC4VEC319HintOrthonormalEnum(&localEnd, &frame,
                                                                               &last, 0);
        VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX4PC4VEC319HintOrthonormalEnum(
            &localVelocity, &frame, &lastVelocity, 0);
        t = -localEnd.y / localVelocity.y;
        Set(&localApex, localEnd.x + localVelocity.x * t, localEnd.y + localVelocity.y * t, 0.0f);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(apex, &frame, &localApex);
    } else {
        float along = -(vx * gx + vy * gy + vz * gz);
        float gravitySquared = gx * gx + gy * gy + gz * gz;
        float t = along / gravitySquared;

        if (t > 0.0f && t < time) {
            float halfT = 0.5f * t * t;

            Set(apex, sx + vx * t + gx * halfT, sy + vy * t + gy * halfT, sz + vz * t + gz * halfT);
        } else {
            CopyVector(apex, &last);
        }
    }
    CopyVector(end, &last);
}
