/* VEC_Slerp__FP4VEC3PC4VEC3T1f -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the unit vector a towards the unit vector b by the fraction t of the
 * angle between them, around their cross product; vectors that are nearly
 * parallel give b itself.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float cosf(float x);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC3 *axis, float sine,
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

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

void VEC_Slerp__FP4VEC3PC4VEC3T1f(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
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
    length = Sqrt(lengthSquared);
    angle = atan2f(length, Dot(a, b)) * t;
    inverse = 1.0f / length;
    axis.x = inverse * cross.x;
    axis.y = inverse * cross.y;
    axis.z = inverse * cross.z;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    RotateVec3__FP4VEC3PC4VEC3T1ff(out, a, &axis, sine, cosine);
}
