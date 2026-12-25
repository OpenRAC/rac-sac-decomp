/* func_001136A0 -- 480 bytes.
 *
 * Turns the unit vector a towards the unit vector b by the fraction t of the
 * angle between them, around their cross product; vectors that are nearly
 * parallel give b itself.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VEC_Slerp__FP4VEC3PC4VEC3T1f.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

extern float sqrtf(float x);
extern float func_0017AE18(float y, float x);   /* atan2f */
extern float func_0017A9B8(float x);   /* cosf */
extern void func_001129D8(VEC3 *out, const VEC3 *v, const VEC3 *axis, float sine,
                                           float cosine);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Set(out, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_001136A0(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    VEC3 cross;
    VEC3 axis;
    float lengthSquared;
    float length;
    float inverse;
    float angle;
    float sine;
    float cosine;

    Cross(&cross, a, b);
    lengthSquared = LengthSquared(&cross);
    if (lengthSquared < 1.0000001e-06f) {
        Copy(out, b);
        return;
    }
    length = sqrtf(lengthSquared);
    angle = func_0017AE18(length, Dot(a, b)) * t;
    inverse = 1.0f / length;
    axis.x = inverse * cross.x;
    axis.y = inverse * cross.y;
    axis.z = inverse * cross.z;
    cosine = func_0017A9B8(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    func_001129D8(out, a, &axis, sine, cosine);
}
