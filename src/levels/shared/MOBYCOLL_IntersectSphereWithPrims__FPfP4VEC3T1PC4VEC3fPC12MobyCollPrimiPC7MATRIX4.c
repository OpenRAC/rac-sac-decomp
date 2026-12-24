/* MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4 -- 1580 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Intersects a sphere with a list of collision primitives (spheres, upright capsules and
 * boxes) placed by a matrix. Each hit updates the radius and gives a new contact point and
 * normal; the last radius is written out and the result tells whether anything was hit.
 * In the ordinary box case the offset is also stored in a local vector that is not read
 * again; the retail code does the same.
 */

#define MIN_LENGTH_SQ 9.5367431640625e-07f

enum {
    PRIM_SPHERE = 0,
    PRIM_CAPSULE = 4,
    PRIM_BOX = 5
};

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MobyCollShape {
    VEC3 center;                        /* 0x00 */
    float unk_0C;                       /* 0x0C */
    union {
        struct {
            float radius;
            float height;
        } round;
        VEC3 halfSize;
    } size;                             /* 0x10 */
    float unk_1C[2];                    /* 0x1C */
} MobyCollShape;

typedef struct MobyCollPrim {
    int type;                           /* 0x00 */
    MobyCollShape shape;                /* 0x04 */
} MobyCollPrim;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulInvertMat4x3Vec3__FP4VEC3PC7MATRIX4PC4VEC325HintUniformOrthogonalEnum(VEC3 *out, const MATRIX4 *m, const VEC3 *v, int hint);
extern int IntersectSphereWithCapsuleUp__FPfP4VEC3T1PC4VEC3fT3ff(float *depth, VEC3 *hit, VEC3 *normal, const VEC3 *center, float radius, const VEC3 *base, float capsuleRadius, float height);
extern float NearestPointOnUniformOBBToPoint__FP4VEC3PC4VEC3N51(VEC3 *out, const VEC3 *center, const VEC3 *halfSize, const VEC3 *right, const VEC3 *up, const VEC3 *at, const VEC3 *point);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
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

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = LengthSq(v);

    if (!(lengthSq < MIN_LENGTH_SQ)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ float ClampToZero(float x)
{
    return (x + __builtin_fabsf(x)) * 0.5f;
}

int MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(float *outRadius, VEC3 *hit, VEC3 *normal, const VEC3 *center, float radius, const MobyCollPrim *prims, int primCount, const MATRIX4 *mtx)
{
    const MobyCollPrim *prim = prims;
    float scaleSq = LengthSq((const VEC3 *)&mtx->row[0]);
    const MobyCollPrim *end = prim + primCount;
    int result = 0;
    VEC3 pos;
    VEC3 delta;
    VEC3 dir;

    for (; prim != end; prim++) {
        const MobyCollShape *shape = &prim->shape;

        switch (prim->type) {
        case PRIM_SPHERE: {
            float primRadius = shape->size.round.radius * sqrtf(scaleSq);
            float distSq;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, mtx, &shape->center);
            Sub(&delta, center, &pos);
            distSq = LengthSq(&delta);
            if (distSq < (radius + primRadius) * (radius + primRadius)) {
                if (distSq < MIN_LENGTH_SQ) {
                    radius = 0.0f;
                    Copy(normal, &G_UpVector);
                    Copy(hit, center);
                } else {
                    float dist = sqrtf(distSq);
                    float depth = ClampToZero(dist - primRadius);

                    Scale(&dir, &delta, 1.0f / dist);
                    radius = depth;
                    AddScaled(hit, center, &dir, -depth);
                    Copy(normal, &dir);
                }
                result = 1;
            }
            break;
        }
        case PRIM_CAPSULE: {
            float scale = sqrtf(scaleSq);
            float primRadius = shape->size.round.radius * scale;
            float height = shape->size.round.height * scale;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, mtx, &shape->center);
            if (IntersectSphereWithCapsuleUp__FPfP4VEC3T1PC4VEC3fT3ff(&radius, hit, normal, center, radius, &pos, primRadius, height)) {
                result = 1;
            }
            break;
        }
        case PRIM_BOX: {
            float distSq;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, mtx, &shape->center);
            distSq = NearestPointOnUniformOBBToPoint__FP4VEC3PC4VEC3N51(&delta, &pos, &shape->size.halfSize, (const VEC3 *)&mtx->row[0], (const VEC3 *)&mtx->row[1], (const VEC3 *)&mtx->row[2], center);
            if (distSq < radius * radius) {
                VEC3 offset;

                if (distSq < MIN_LENGTH_SQ) {
                    const VEC3 *axis;
                    float dx;
                    float dy;
                    float dz;
                    unsigned char negative;

                    VEC_MulInvertMat4x3Vec3__FP4VEC3PC7MATRIX4PC4VEC325HintUniformOrthogonalEnum(&offset, mtx, center, 0);
                    dx = shape->size.halfSize.x - __builtin_fabsf(offset.x);
                    dy = shape->size.halfSize.y - __builtin_fabsf(offset.y);
                    dz = shape->size.halfSize.z - __builtin_fabsf(offset.z);
                    if (dx < dy && dx < dz) {
                        radius += dx;
                        axis = (const VEC3 *)&mtx->row[0];
                        negative = offset.x <= 0.0f;
                    } else if (dy < dx && dy < dz) {
                        radius += dy;
                        axis = (const VEC3 *)&mtx->row[1];
                        negative = offset.y <= 0.0f;
                    } else {
                        radius += dz;
                        axis = (const VEC3 *)&mtx->row[2];
                        negative = offset.z <= 0.0f;
                    }
                    if (negative) {
                        Copy(normal, axis);
                    } else {
                        Negate(normal, axis);
                    }
                    Normalize(normal);
                    AddScaled(hit, center, normal, radius);
                } else {
                    float dist = sqrtf(distSq);
                    float scale = -1.0f / dist;
                    float offsetX = delta.x - center->x;
                    float offsetY = delta.y - center->y;
                    float offsetZ = delta.z - center->z;

                    Copy(hit, &delta);
                    normal->x = scale * offsetX;
                    normal->y = scale * offsetY;
                    normal->z = scale * offsetZ;
                    offset.x = offsetX;
                    offset.y = offsetY;
                    offset.z = offsetZ;
                    radius = dist;
                }
                result = 1;
            }
            break;
        }
        }
    }
    *outRadius = radius;
    return result;
}
