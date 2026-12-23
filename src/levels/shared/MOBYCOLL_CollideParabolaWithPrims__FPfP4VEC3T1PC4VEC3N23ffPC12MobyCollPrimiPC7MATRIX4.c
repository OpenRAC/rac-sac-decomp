/* MOBYCOLL_CollideParabolaWithPrims__FPfP4VEC3T1PC4VEC3N23ffPC12MobyCollPrimiPC7MATRIX4 -- 1284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the first contact of a ball on a parabolic path with the spheres,
 * capsules and boxes of an object, and gives its time, position and normal.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct {
    VEC3 center;                            /* 0x00 */
    float unk_0C;
    float radius;                           /* 0x10 */
    float height;                           /* 0x14 */
} CollRound;

typedef struct {
    int type;                               /* 0x00 */
    union {
        CollRound round;
        struct {
            VEC3 center;                    /* 0x04 */
            float unk_10;
            VEC3 extent;                    /* 0x14 */
        } box;
        char pad_04[0x24];
    } u;
} MobyCollPrim;                             /* 0x28 */

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int IntersectParabolaWithSphere__FPfPC4VEC3N21fT1f(float *time, const VEC3 *pos, const VEC3 *vel,
    const VEC3 *accel, float maxTime, const VEC3 *center, float radius);
extern int IntersectParabolaWithCapsule__FPfT0PC4VEC3N22fT2T2ff(float *time, float *along, const VEC3 *pos,
    const VEC3 *vel, const VEC3 *accel, float maxTime, const VEC3 *base, const VEC3 *axis,
    float height, float radius);
extern int CollideParabolaWithBox__FPfP4VEC3T1PC4VEC3N23ffT3T3PC7MATRIX4(float *time, VEC3 *point,
    VEC3 *normal, const VEC3 *pos, const VEC3 *vel, const VEC3 *accel, float radius, float maxTime,
    const VEC3 *center, const VEC3 *extent, const MATRIX4 *m);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, float s, const VEC3 *v)
{
    float x = s * v->x;
    float y = s * v->y;
    float z = s * v->z;
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void ParabolaAt(VEC3 *out, const VEC3 *pos, const VEC3 *vel, const VEC3 *accel, float t)
{
    float half = t * 0.5f * t;
    float x = pos->x + vel->x * t;
    float y = pos->y + vel->y * t;
    float z = pos->z + vel->z * t;
    x += accel->x * half;
    y += accel->y * half;
    z += accel->z * half;
    out->x = x;
    out->y = y;
    out->z = z;
}

int MOBYCOLL_CollideParabolaWithPrims__FPfP4VEC3T1PC4VEC3N23ffPC12MobyCollPrimiPC7MATRIX4(
    float *outTime, VEC3 *outPoint, VEC3 *outNormal, const VEC3 *pos, const VEC3 *vel, const VEC3 *accel,
    float radius, float maxTime, const MobyCollPrim *prims, int count, const MATRIX4 *m)
{
    VEC3 hitPoint;
    VEC3 hitNormal;
    VEC3 center;
    VEC3 at;
    VEC3 delta;
    VEC3 base;
    VEC3 fromAxis;
    int hit = 0;
    float scaleSq = Dot((const VEC3 *)&m->row[0], (const VEC3 *)&m->row[0]);
    const MobyCollPrim *end = prims + count;

    for (; prims != end; prims++) {
        switch (prims->type) {
        case 0: {
            const CollRound *sphere = &prims->u.round;
            float time;
            float r = sphere->radius * sqrtf(scaleSq);
            float reach;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&center, m, &sphere->center);
            reach = r + radius;
            if (IntersectParabolaWithSphere__FPfPC4VEC3N21fT1f(&time, pos, vel, accel, maxTime, &center, reach)) {
                maxTime = time;
                hit = 1;
                ParabolaAt(&at, pos, vel, accel, maxTime);
                Sub(&delta, &at, &center);
                Scale(&hitNormal, 1.0f / reach, &delta);
                AddScaled(&hitPoint, &center, &hitNormal, r);
            }
            break;
        }
        case 4: {
            const CollRound *capsule = &prims->u.round;
            float time;
            float along;
            float scale = sqrtf(scaleSq);
            float r = capsule->radius * scale;
            float height = capsule->height * scale;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&center, m, &capsule->center);
            if (IntersectParabolaWithCapsule__FPfT0PC4VEC3N22fT2T2ff(&time, &along, pos, vel, accel, maxTime,
                                                                     &center, &G_UpVector, height, r)) {
                maxTime = time;
                hit = 1;
                ParabolaAt(&at, pos, vel, accel, maxTime);
                base = center;
                base.y += along;
                Sub(&fromAxis, &at, &base);
                Scale(&hitNormal, 1.0f / sqrtf(Dot(&fromAxis, &fromAxis)), &fromAxis);
                AddScaled(&hitPoint, &base, &hitNormal, r);
            }
            break;
        }
        case 5: {
            float time;

            if (CollideParabolaWithBox__FPfP4VEC3T1PC4VEC3N23ffT3T3PC7MATRIX4(&time, &hitPoint, &hitNormal,
                    pos, vel, accel, radius, maxTime, &prims->u.box.center, &prims->u.box.extent, m)) {
                maxTime = time;
                hit = 1;
            }
            break;
        }
        }
    }
    if (hit) {
        *outTime = maxTime;
        *outPoint = hitPoint;
        *outNormal = hitNormal;
    }
    return hit;
}
