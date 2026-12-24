/* MOBYCOLL_ContactSphereWithPrims__FP16COL_ContactPointPC7MATRIX3PC4VEC3fPC12MobyCollPrimiPC7MATRIX4 -- 1596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a sphere against the collision primitives of a moby: spheres, upright
 * capsules and boxes. The vector out of each contact is turned by a second
 * matrix and kept, if it is the shortest, for the axis direction it follows.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0224A0.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct COL_ContactPoint {
    VEC3 offset;      /* 0x00 */
    float distanceSq; /* 0x0C */
} COL_ContactPoint;

typedef struct PrimVolume {
    VEC3 center;      /* 0x00 */
    float unk_0C;
    VEC3 size;        /* 0x10 */
} PrimVolume;

typedef struct MobyCollPrim {
    int type;          /* 0x00 */
    PrimVolume volume; /* 0x04 */
    char pad_20[8];
} MobyCollPrim;

#define ALIGNED __attribute__((aligned(16)))

/* The vectors of the three primitive types share one stack area; each starts on a quadword. */
typedef struct SphereWork {
    VEC3 base ALIGNED;
    VEC3 delta ALIGNED;
    VEC3 offset ALIGNED;
    VEC3 result ALIGNED;
} SphereWork;

typedef struct CapsuleWork {
    VEC3 base ALIGNED;
    VEC3 point ALIGNED;
    VEC3 normal ALIGNED;
    char pad_30[0x10];
    VEC3 offset ALIGNED;
    VEC3 result ALIGNED;
    float depth ALIGNED;
} CapsuleWork;

typedef struct BoxWork {
    VEC3 base ALIGNED;
    VEC3 point ALIGNED;
    VEC3 offset ALIGNED;
    VEC3 result ALIGNED;
} BoxWork;

typedef union Work {
    SphereWork sphere;
    CapsuleWork capsule;
    BoxWork box;
} Work;

extern unsigned char D_L01_0024EBAC;
extern float sqrtf(float x);
extern float fabsf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void DEBUGDRAW_DrawSphere__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int color);
extern int IntersectSphereWithCapsuleUp__FPfP4VEC3T1PC4VEC3fT3ff(float *depth, VEC3 *point, VEC3 *normal, const VEC3 *center, float radius, const VEC3 *base, float size, float height);
extern float NearestPointOnUniformOBBToPoint__FP4VEC3PC4VEC3N51(VEC3 *out, const VEC3 *center, const VEC3 *extent, const VEC4 *x, const VEC4 *y, const VEC4 *z, const VEC3 *point);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, float s, const VEC3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ float ClampLow(float x)
{
    return (x + fabsf(x)) * 0.5f;
}

static __inline__ int MainDirection(const VEC3 *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;
    float across = fabsf(x);
    float up = fabsf(y);
    float along = fabsf(z);
    int direction;

    if (across >= up && across >= along)
        direction = x < 0.0f ? 0 : 1;
    else if (up >= along)
        direction = y < 0.0f ? 2 : 3;
    else
        direction = z < 0.0f ? 4 : 5;
    return direction;
}

static __inline__ void AddContact(COL_ContactPoint *contacts, const VEC3 *offset)
{
    COL_ContactPoint *contact = &contacts[MainDirection(offset)];
    float distanceSq = LengthSq(offset);

    if (distanceSq < contact->distanceSq) {
        contact->offset = *offset;
        contact->distanceSq = distanceSq;
    }
}

void MOBYCOLL_ContactSphereWithPrims__FP16COL_ContactPointPC7MATRIX3PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(COL_ContactPoint *contacts, const MATRIX3 *local, const VEC3 *center, float radius, const MobyCollPrim *prims, int count, const MATRIX4 *matrix)
{
    const MobyCollPrim *end = prims + count;
    float scaleSq = LengthSq((const VEC3 *)&matrix->row[0]);
    Work work;

    for (; prims != end; prims++) {
        switch (prims->type) {
        case 0: {
            const PrimVolume *volume = &prims->volume;
            float size = volume->size.x * Sqrt(scaleSq);
            float reach;
            float distanceSq;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&work.sphere.base, matrix, &volume->center);
            Sub(&work.sphere.delta, center, &work.sphere.base);
            distanceSq = LengthSq(&work.sphere.delta);
            reach = radius + size;
            if (distanceSq < reach * reach) {
                if (distanceSq < 9.5367431640625e-07f) {
                    work.sphere.offset.x = 0.0f;
                    work.sphere.offset.y = 0.0f;
                    work.sphere.offset.z = 0.0f;
                } else {
                    float length = Sqrt(distanceSq);

                    Scale(&work.sphere.offset, -ClampLow(length - size) / length, &work.sphere.delta);
                }
                VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&work.sphere.result, local, &work.sphere.offset);
                AddContact(contacts, &work.sphere.result);
                if (D_L01_0024EBAC) {
                    DEBUGDRAW_DrawSphere__FPC4VEC3fUi(&work.sphere.base, size, 0xFF0000FF);
                }
            }
            break;
        }
        case 4: {
            const PrimVolume *volume = &prims->volume;
            float scale = Sqrt(scaleSq);
            float size = volume->size.x * scale;
            float height = volume->size.y * scale;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&work.capsule.base, matrix, &volume->center);
            if (IntersectSphereWithCapsuleUp__FPfP4VEC3T1PC4VEC3fT3ff(&work.capsule.depth, &work.capsule.point, &work.capsule.normal, center, radius, &work.capsule.base, size, height)) {
                Sub(&work.capsule.offset, &work.capsule.point, center);
                VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&work.capsule.result, local, &work.capsule.offset);
                AddContact(contacts, &work.capsule.result);
            }
            break;
        }
        case 5:
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&work.box.base, matrix, &prims->volume.center);
            if (NearestPointOnUniformOBBToPoint__FP4VEC3PC4VEC3N51(&work.box.point, &work.box.base, &prims->volume.size, &matrix->row[0], &matrix->row[1], &matrix->row[2], center) < radius * radius) {
                Sub(&work.box.offset, &work.box.point, center);
                VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&work.box.result, local, &work.box.offset);
                AddContact(contacts, &work.box.result);
            }
            break;
        }
    }
}
