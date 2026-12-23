/* COL_CheckCapsuleSphereClsn__FRC7CapsuleRC6SphereP4VEC3T2 -- 1196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a capsule whose radius varies from end to end against a sphere.
 * On contact it can return the contact point on the capsule and the
 * vector that pushes the sphere out of it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Capsule {
    VEC3 start;        /* 0x00 */
    VEC3 end;          /* 0x0C */
    VEC3 axis;         /* 0x18 */
    float startRadius; /* 0x24 */
    float endRadius;   /* 0x28 */
} Capsule;

typedef struct Sphere {
    VEC3 pos;     /* 0x00 */
    float radius; /* 0x0C */
} Sphere;

extern const VEC3 D_L01_002BA868;
extern float sqrtf(float x);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void ScaleAdd(VEC3 *out, const VEC3 *v, float s, const VEC3 *base)
{
    out->x = s * v->x + base->x;
    out->y = s * v->y + base->y;
    out->z = s * v->z + base->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

int COL_CheckCapsuleSphereClsn__FRC7CapsuleRC6SphereP4VEC3T2(const Capsule *capsule, const Sphere *sphere,
                                                             VEC3 *contact, VEC3 *push)
{
    VEC3 closest;
    VEC3 delta;
    VEC3 toSphere;
    float radius;
    float reach;
    float lengthSq;
    float dist;

    Sub(&toSphere, &sphere->pos, &capsule->start);
    lengthSq = Dot(&capsule->axis, &capsule->axis);
    if (lengthSq > 0.00001f) {
        float t = Dot(&toSphere, &capsule->axis);

        if (t <= 0.0f) {
            closest = capsule->start;
            radius = capsule->startRadius;
            delta = toSphere;
        } else if (t >= lengthSq) {
            closest = capsule->end;
            radius = capsule->endRadius;
            Sub(&delta, &sphere->pos, &closest);
        } else {
            t /= lengthSq;
            radius = (capsule->endRadius - capsule->startRadius) * t + capsule->startRadius;
            Scale(&closest, &capsule->axis, t);
            Add(&closest, &closest, &capsule->start);
            Sub(&delta, &sphere->pos, &closest);
        }
    } else {
        radius = *Max(&capsule->startRadius, &capsule->endRadius);
        closest = capsule->start;
        delta = toSphere;
    }

    lengthSq = Dot(&delta, &delta);
    reach = radius + sphere->radius;
    if (lengthSq > reach * reach) {
        return 0;
    }
    if (contact == 0 && push == 0) {
        return 1;
    }

    if (lengthSq > 0.00001f) {
        dist = sqrtf(lengthSq);
        if (contact != 0) {
            ScaleAdd(contact, &delta, radius / dist, &closest);
        }
        if (push != 0) {
            Scale(push, &delta, (reach + 0.00001f) / dist - 1.0f);
        }
    } else {
        VEC3 up = D_L01_002BA868;

        Cross(&delta, &up, &capsule->axis);
        lengthSq = Dot(&delta, &delta);
        if (lengthSq > 0.00001f) {
            dist = sqrtf(lengthSq);
        } else {
            dist = 1.0f;
            delta.x = 1.0f;
            delta.y = 0.0f;
            delta.z = 0.0f;
        }
        if (contact != 0) {
            ScaleAdd(contact, &delta, radius / dist, &closest);
        }
        if (push != 0) {
            Scale(push, &delta, (reach + 0.00001f) / dist);
        }
    }
    return 1;
}
