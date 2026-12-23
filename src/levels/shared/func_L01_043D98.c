/* func_L01_043D98 -- 6544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a tapered limb (a cone swept from a movable base to a round tip)
 * against one triangle, works out where the limb has to swing to clear it and
 * keeps the most urgent contact in the limb's result block.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct LimbShape {
    VEC3 origin;     /* 0x00 */
    VEC3 restBase;   /* 0x0C */
    VEC3 tip;        /* 0x18 */
    float tipRadius; /* 0x24 */
    float baseRadius;/* 0x28 */
    char pad_2C[0xC];
    float restU;     /* 0x38 */
    float restV;     /* 0x3C */
    VEC3 axisU;      /* 0x40 */
    VEC3 axisV;      /* 0x4C */
    float minU;      /* 0x58 */
    float maxU;      /* 0x5C */
    float maxV;      /* 0x60 */
    VEC3 up;         /* 0x64 */
} LimbShape;

typedef struct LimbQuery {
    MATRIX3 basis;    /* 0x00 */
    VEC3 offset;      /* 0x24 */
    char pad_30[0xC];
    float radius;     /* 0x3C */
    float halfWidth;  /* 0x40 */
    float field_44;
    float field_48;
    float length;     /* 0x4C */
    float invLength;  /* 0x50 */
    float field_54;
    float field_58;
    char pad_5C[0x18];
    VEC3 hitOffset;   /* 0x74 */
    VEC3 hitBase;     /* 0x80 */
    char pad_8C[4];
    float hitU;       /* 0x90 */
    float hitV;       /* 0x94 */
    VEC3 farBase;     /* 0x98 */
    float farDist2;   /* 0xA4 */
    float farU;       /* 0xA8 */
    float farV;       /* 0xAC */
    VEC3 hitDelta;    /* 0xB0 */
    float hitRatio;   /* 0xBC */
    float hitDepth;   /* 0xC0 */
} LimbQuery;

typedef struct LimbTriangle {
    VEC3 v[3];        /* 0x00 */
    VEC3 local[3];    /* 0x24 */
} LimbTriangle;

extern const VEC3 g_zeroVec3;
extern const VEC3 G_AtVector;
extern float sqrtf(float x);
extern int IntersectSphereWithTriangle__FP4VEC3PC4VEC3fT1N21(VEC3 *hit, const VEC3 *center, float radius,
                                                                       const VEC3 *a, const VEC3 *b, const VEC3 *c);
extern int func_L01_014C68(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *n, float dist, float radius,
                           float length);
extern void func_L01_014958(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *p, float radius, const VEC3 *n,
                            float length, const VEC3 *up);
extern int func_L01_0151D0(float *err, VEC3 *out, VEC3 *points, const VEC3 *v, int count, const VEC3 *n, float d,
                           float length, float radius, float halfWidth, float field_54, float field_58);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(VEC3 *out, const MATRIX3 *m,
                                                                                 const VEC3 *v, int hint);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(VEC3 *o, const VEC3 *a, const VEC3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Sub(VEC3 *o, const VEC3 *a, const VEC3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *o, const VEC3 *a, const VEC3 *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *o, float s, const VEC3 *a)
{
    o->x = s * a->x;
    o->y = s * a->y;
    o->z = s * a->z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void ScaleAdd(VEC3 *o, const VEC3 *p, const VEC3 *a, float s)
{
    o->x = p->x + a->x * s;
    o->y = p->y + a->y * s;
    o->z = p->z + a->z * s;
}

static __inline__ void BasisFromAt(MATRIX3 *m, float s, const VEC3 *v)
{
    Scale(&m->row[2], s, v);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&m->row[0], &m->row[1], &m->row[2]);
}

static __inline__ float Sq(float x)
{
    return x * x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float inv = 1.0f / sqrtf(Dot(v, v));
    Scale(v, inv, v);
}

static __inline__ unsigned char SafeNormalize(VEC3 *v)
{
    float len2 = Dot(v, v);
    float inv;

    if (len2 < 9.5367432e-07f)
        return 0;
    inv = 1.0f / sqrtf(len2);
    Scale(v, inv, v);
    return 1;
}

static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *other)
{
    float len2 = Dot(v, v);
    float inv;

    if (len2 < 9.5367432e-07f) {
        v->x = other->x;
        v->y = other->y;
        v->z = other->z;
    } else {
        inv = 1.0f / sqrtf(len2);
        Scale(v, inv, v);
    }
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo)
        return lo;
    if (*hi < *v)
        return hi;
    return v;
}

/* All three corners lie beyond the same end of the range. */
static __inline__ unsigned char OutsideX(const VEC3 *v, float lo, float hi)
{
    if (v[0].x < lo && v[1].x < lo && v[2].x < lo)
        return 1;
    if (v[0].x > hi && v[1].x > hi && v[2].x > hi)
        return 1;
    return 0;
}

static __inline__ unsigned char OutsideY(const VEC3 *v, float lo, float hi)
{
    if (v[0].y < lo && v[1].y < lo && v[2].y < lo)
        return 1;
    if (v[0].y > hi && v[1].y > hi && v[2].y > hi)
        return 1;
    return 0;
}

/* Swing axis for a contact whose own cross product is degenerate. */
static __inline__ unsigned char FindSwingAxis(VEC3 *n, const VEC3 *dir, const VEC3 *up, const VEC3 *v, const VEC3 *side)
{
    VEC3 e1;
    VEC3 e2;
    VEC3 face;

    Cross(n, dir, up);
    if (SafeNormalize(n))
        return 1;
    Sub(&e1, &v[1], &v[0]);
    Sub(&e2, &v[2], &v[1]);
    Cross(&face, &e1, &e2);
    Cross(n, dir, &face);
    if (SafeNormalize(n))
        return 1;
    Cross(n, dir, side);
    return SafeNormalize(n);
}

static __inline__ unsigned char ConeHit(float *err, VEC3 *hit, VEC3 *normal, const MATRIX3 *m,
                                        const LimbTriangle *tri, int isLocal, float length, float radius, float halfWidth,
                                        float field_54, float field_58)
{
    const VEC3 *v;
    VEC3 local[3];
    VEC3 e1;
    VEC3 e2;
    VEC3 n;
    VEC3 points[5];
    VEC3 res;
    float d;

    if (isLocal) {
        v = tri->local;
    } else {
        VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&local[0], m, &tri->v[0], 0);
        VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&local[1], m, &tri->v[1], 0);
        VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&local[2], m, &tri->v[2], 0);
        v = local;
    }
    Sub(&e1, &v[1], &v[0]);
    Sub(&e2, &v[2], &v[1]);
    Cross(&n, &e1, &e2);
    NormalizeOr(&n, &G_AtVector);
    d = -Dot(&n, &v[0]);
    if (OutsideX(v, -halfWidth, halfWidth))
        return 0;
    if (OutsideY(v, -halfWidth, halfWidth))
        return 0;
    if (!func_L01_0151D0(err, &res, points, v, 3, &n, d, length, radius, halfWidth, field_54, field_58))
        return 0;
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(hit, m, &res);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(normal, m, &n);
    return 1;
}

/* Tests the limb in its rest pose. */
static __inline__ unsigned char ConeHitAtRest(float *err, VEC3 *hit, VEC3 *normal, const LimbQuery *query,
                                              const LimbTriangle *tri)
{
    *err = 0.0f;
    return ConeHit(err, hit, normal, &query->basis, tri, 1, query->length, query->radius, query->halfWidth,
        query->field_54, query->field_58);
}

/* Radius of the limb at a fraction of its length, counted from the tip. */
static __inline__ float RadiusAt(const LimbShape *shape, float t)
{
    return (shape->baseRadius - shape->tipRadius) * t + shape->tipRadius;
}

static __inline__ float SwingRatio(float dist2, const LimbQuery *query, const LimbShape *shape, float depth)
{
    float dist;
    float radius;

    if (dist2 < 9.5367432e-07f)
        return 0.0f;
    dist = sqrtf(dist2);
    radius = RadiusAt(shape, depth * query->invLength);
    return dist / radius;
}

/* Keeps the contact if it is more urgent than the one found so far. */
static __inline__ void KeepContact(LimbQuery *query, const LimbShape *shape, const VEC3 *swung, const VEC3 *offset,
                                   const VEC3 *base, const VEC3 *delta, float length, float depth, float u, float v)
{
    VEC3 turn;
    VEC3 reach;
    VEC3 end;
    VEC3 result;
    float s;
    float dist2;
    float ratio;

    s = length / depth;
    Sub(&turn, swung, offset);
    Scale(&reach, s, &turn);
    Add(&end, base, &reach);
    Sub(&result, &end, &shape->tip);
    dist2 = Dot(delta, delta);
    ratio = SwingRatio(dist2, query, shape, depth);
    if (ratio < query->hitRatio || (ratio == 0.0f && depth < query->hitDepth)) {
        query->hitRatio = ratio;
        query->hitDepth = depth;
        query->hitOffset = result;
        query->hitDelta = *delta;
        query->hitBase = *base;
        query->hitU = u;
        query->hitV = v;
    }
}

void func_L01_043D98(LimbQuery *query, const LimbShape *shape, const LimbTriangle *tri)
{
    VEC3 hit;
    VEC3 swung;
    VEC3 delta;
    VEC3 base;
    VEC3 offset;
    float length;
    float depth;
    float u;
    float v;
    unsigned char touching;

    touching = IntersectSphereWithTriangle__FP4VEC3PC4VEC3fT1N21(&hit, &g_zeroVec3, query->radius,
        &tri->v[0], &tri->v[1], &tri->v[2]);
    if (touching && Dot(&hit, &query->basis.row[2]) <= 0.0f) {
        offset = query->offset;
        base = shape->restBase;
        u = shape->restU;
        v = shape->restV;
        length = query->length;
        depth = length;
        {
            VEC3 dir;
            VEC3 axis;
            float dist2;

            Sub(&dir, &hit, &offset);
            Sub(&delta, &hit, &g_zeroVec3);
            dist2 = Dot(&delta, &delta);
            Cross(&axis, &dir, &delta);
            if (dist2 < 0.0001f || !SafeNormalize(&axis)) {
                if (!FindSwingAxis(&axis, &dir, &shape->up, tri->v, &shape->axisU))
                    return;
            }
            {
                VEC3 pole;

                if (dist2 < 0.0001f) {
                    Cross(&pole, &axis, &shape->up);
                    if (!SafeNormalize(&pole))
                        return;
                } else {
                    float inv = 1.0f / sqrtf(dist2);
                    Scale(&pole, -inv, &delta);
                }
                if (!func_L01_014C68(&swung, &offset, &pole, &axis, Dot(&pole, &hit), shape->baseRadius, depth))
                    return;
            }
        }
    } else {
        float err;
        float t;
        float radius;

        {
            VEC3 normal;
            VEC3 along;

            if (!ConeHitAtRest(&err, &hit, &normal, query, tri))
                return;
            t = Dot(&hit, &query->basis.row[2]);
            Scale(&along, t, &query->basis.row[2]);
            radius = Lerp(shape->baseRadius, shape->tipRadius, t * query->invLength);
            if (err > 1.0000001e-06f && t > shape->baseRadius) {
                Sub(&delta, &hit, &along);
                {
                    VEC3 side;
                    VEC3 moved;
                    VEC3 reach;
                    VEC3 shift;
                    MATRIX3 basis;
                    float s;
                    float inv;
                    float dist2;
                    float offU;
                    float offV;
                    float lo;

                    Cross(&side, &hit, &delta);
                    Normalize(&side);
                    func_L01_014958(&moved, &g_zeroVec3, &along, &hit, radius, &side, t, &shape->up);
                    s = query->length / t;
                    Scale(&reach, s, &moved);
                    Sub(&shift, &reach, &query->offset);
                    offU = shape->restU + Dot(&shift, &shape->axisU);
                    u = *Clamp(&offU, &shape->minU, &shape->maxU);
                    offV = shape->restV + Dot(&shift, &shape->axisV);
                    lo = -shape->maxV;
                    v = *Clamp(&offV, &lo, &shape->maxV);
                    ScaleAdd(&base, &shape->origin, &shape->axisU, u);
                    ScaleAdd(&base, &base, &shape->axisV, v);
                    Sub(&offset, &base, &shape->tip);
                    dist2 = Sq(u - shape->restU) + Sq(v - shape->restV);
                    if (dist2 > query->farDist2) {
                        query->farDist2 = dist2;
                        query->farBase = base;
                        query->farU = u;
                        query->farV = v;
                    }
                    length = sqrtf(Dot(&offset, &offset));
                    inv = 1.0f / length;
                    BasisFromAt(&basis, inv, &offset);
                    if (!ConeHit(&err, &hit, &normal, &basis, tri, 0, length, query->radius, query->halfWidth,
                        length * query->field_44, inv * query->field_48))
                        return;
                    t = Dot(&hit, &basis.row[2]);
                    depth = length - t;
                    if (depth < shape->tipRadius)
                        return;
                    radius = RadiusAt(shape, depth * inv);
                    Scale(&along, t, &basis.row[2]);
                }
            } else {
                depth = query->length - t;
                if (depth < shape->tipRadius)
                    return;
                offset = query->offset;
                length = query->length;
                base = shape->restBase;
                u = shape->restU;
                v = shape->restV;
            }
            {
                VEC3 dir;
                VEC3 axis;

                Sub(&delta, &hit, &along);
                Sub(&dir, &hit, &offset);
                Cross(&axis, &dir, &delta);
                if (Dot(&delta, &delta) < 0.0001f || !SafeNormalize(&axis)) {
                    if (!FindSwingAxis(&axis, &dir, &shape->up, tri->v, &shape->axisU))
                        return;
                }
                func_L01_014958(&swung, &offset, &along, &hit, radius, &axis, depth, &shape->up);
            }
        }
    }

    KeepContact(query, shape, &swung, &offset, &base, &delta, length, depth, u, v);
}
