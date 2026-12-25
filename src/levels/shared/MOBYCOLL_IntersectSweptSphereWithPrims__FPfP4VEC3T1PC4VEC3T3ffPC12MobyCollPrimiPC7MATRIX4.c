/* MOBYCOLL_IntersectSweptSphereWithPrims__FPfP4VEC3T1PC4VEC3T3ffPC12MobyCollPrimiPC7MATRIX4 -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps a sphere against the sphere and capsule primitives of a moby and
 * reports the earliest hit. The retail code tells type 5 apart in an empty case.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MobyCollPrim {
    int type;       /* 0x00 */
    float shape[9]; /* 0x04, centre, padding, then radius and height or the box */
} MobyCollPrim;

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const float *m, const float *v);
extern int IntersectSweptSphereWithSphereAllowDepenetration__FPfP4VEC3T1PC4VEC3T3ffT3f(
    float *time, VEC3 *point, VEC3 *normal, const VEC3 *start, const VEC3 *move,
    float maxTime, float radius, const VEC3 *center, float sphereRadius);
extern int IntersectSweptSphereWithCapsule__FPfP4VEC3T1PC4VEC3T3ffT3T3f(
    float *time, VEC3 *point, VEC3 *normal, const VEC3 *start, const VEC3 *move,
    float maxTime, float radius, const VEC3 *bottom, const VEC3 *top, float capsuleRadius);

/* A capsule that stands straight up from its bottom point. */
static __inline__ int IntersectSweptSphereWithCapsuleUp(
    float *time, VEC3 *point, VEC3 *normal, const VEC3 *start, const VEC3 *move,
    float maxTime, float radius, const VEC3 *bottom, float capsuleRadius, float height)
{
    VEC3 top;

    top.x = bottom->x;
    top.y = bottom->y + height;
    top.z = bottom->z;
    return (unsigned char)IntersectSweptSphereWithCapsule__FPfP4VEC3T1PC4VEC3T3ffT3T3f(
        time, point, normal, start, move, maxTime, radius, bottom, &top, capsuleRadius);
}

int MOBYCOLL_IntersectSweptSphereWithPrims__FPfP4VEC3T1PC4VEC3T3ffPC12MobyCollPrimiPC7MATRIX4(
    float *time, VEC3 *point, VEC3 *normal, const VEC3 *start, const VEC3 *move,
    float maxTime, float radius, const MobyCollPrim *prim, int count, const float *m)
{
    float scale = sqrtf(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]);
    const MobyCollPrim *p = prim;
    const MobyCollPrim *end = prim + count;
    int hit;
    VEC3 center;

    for (hit = 0; p != end; p++) {
        switch (p->type) {
        case 0:
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&center, m, p->shape);
            if (IntersectSweptSphereWithSphereAllowDepenetration__FPfP4VEC3T1PC4VEC3T3ffT3f(
                    &maxTime, point, normal, start, move, maxTime, radius, &center,
                    scale * p->shape[4]))
                hit = 1;
            break;
        case 4:
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&center, m, p->shape);
            if (IntersectSweptSphereWithCapsuleUp(
                    &maxTime, point, normal, start, move, maxTime, radius, &center,
                    scale * p->shape[4], scale * p->shape[5]))
                hit = 1;
            break;
        case 5:
            break;
        }
    }
    if (hit) {
        *time = maxTime;
        return 1;
    }
    return 0;
}
