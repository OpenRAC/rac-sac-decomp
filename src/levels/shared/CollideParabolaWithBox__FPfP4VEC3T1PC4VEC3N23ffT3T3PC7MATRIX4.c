/* CollideParabolaWithBox__FPfP4VEC3T1PC4VEC3N23ffT3T3PC7MATRIX4 -- 1420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds when a sphere moving along a parabola first touches an oriented box, and
 * returns the time, the contact point and the normal of the face it touches.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern int IntersectParabolaWithAABB__FPfPC4VEC3N21fT1T1(float *out, const VEC3 *start, const VEC3 *velocity, const VEC3 *acceleration, float maxTime, const VEC3 *center, const VEC3 *extent);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Along(const VEC3 *v, const VEC4 *axis, float scale)
{
    return (v->x * axis->x + v->y * axis->y + v->z * axis->z) * scale;
}

/* Turns a direction into the space of a uniformly scaled matrix. */
static __inline__ void ToLocal(VEC3 *out, const MATRIX4 *m, const VEC3 *v, float scale)
{
    out->x = Along(v, &m->row[0], scale);
    out->y = Along(v, &m->row[1], scale);
    out->z = Along(v, &m->row[2], scale);
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddRadius(VEC3 *out, const VEC3 *v, float radius)
{
    out->x = v->x + radius;
    out->y = v->y + radius;
    out->z = v->z + radius;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SubtractScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x - b->x * scale;
    out->y = a->y - b->y * scale;
    out->z = a->z - b->z * scale;
}

static __inline__ void GetParabolaPoint(VEC3 *out, const VEC3 *start, const VEC3 *velocity, const VEC3 *acceleration, float t)
{
    float half = t * 0.5f * t;
    float x = start->x + velocity->x * t;
    float y = start->y + velocity->y * t;
    float z = start->z + velocity->z * t;

    out->x = x + acceleration->x * half;
    out->y = y + acceleration->y * half;
    out->z = z + acceleration->z * half;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSquared < 9.5367431640625e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float length = sqrtf(lengthSquared);
        float inverse = 1.0f / length;

        out->x = inverse * v->x;
        out->y = inverse * v->y;
        out->z = inverse * v->z;
    }
}

/* Which side of the box a coordinate is on: 1, -1, or unchanged between the two. */
static __inline__ void SetSide(float *side, float value, float extent)
{
    float limit = extent - 0.015625f;

    if (value > limit)
        *side = 1.0f;
    else if (value < -limit)
        *side = -1.0f;
}

int CollideParabolaWithBox__FPfP4VEC3T1PC4VEC3N23ffT3T3PC7MATRIX4(float *time, VEC3 *hit, VEC3 *normal, const VEC3 *start, const VEC3 *velocity, const VEC3 *acceleration, float radius, float maxTime, const VEC3 *center, const VEC3 *extent, const MATRIX4 *m)
{
    VEC3 offset;
    VEC3 localStart;
    VEC3 localVelocity;
    VEC3 localAcceleration;
    VEC3 localExtent;
    VEC3 position;
    float t;
    float scale = 1.0f / Length(&m->row[0]);

    scale *= scale;
    Subtract(&offset, start, &m->pos);
    ToLocal(&localStart, m, &offset, scale);
    ToLocal(&localVelocity, m, velocity, scale);
    ToLocal(&localAcceleration, m, acceleration, scale);
    AddRadius(&localExtent, extent, radius);
    if (!IntersectParabolaWithAABB__FPfPC4VEC3N21fT1T1(&t, &localStart, &localVelocity, &localAcceleration, maxTime, center, &localExtent))
        return 0;

    GetParabolaPoint(&position, &localStart, &localVelocity, &localAcceleration, t);
    {
        VEC3 side = { 0.0f, 0.0f, 0.0f };
        VEC3 contact;

        SetSide(&side.x, position.x, localExtent.x);
        SetSide(&side.y, position.y, localExtent.y);
        SetSide(&side.z, position.z, localExtent.z);
        SubtractScaled(&contact, &position, &side, radius);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(hit, m, &contact);
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(normal, m, &side);
    }
    Normalize(normal, normal, &G_UpVector);
    *time = t;
    return 1;
}
