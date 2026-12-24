/* MOBYCOLL_TestSpheresWithPrims__FPC6SphereiPC12MobyCollPrimiPC7MATRIX4 -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests whether any of several spheres touches one of the sphere, capsule or
 * box primitives of a moby.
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

typedef struct Sphere {
    VEC3 pos;     /* 0x0 */
    float radius; /* 0xC */
} Sphere;

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const float *m, const float *v);
extern int TestSphereWithCapsuleUp__FPC4VEC3fT0ff(
    const VEC3 *pos, float radius, const VEC3 *bottom, float capsuleRadius, float height);
extern int TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(
    const VEC3 *pos, float radiusSq, const VEC3 *center, const float *extent,
    const float *axisX, const float *axisY, const float *axisZ, float scaleSq);

static __inline__ int TestSphereWithSphere(const VEC3 *a, float ra, const VEC3 *b, float rb)
{
    return (b->x - a->x) * (b->x - a->x) + (b->y - a->y) * (b->y - a->y)
        + (b->z - a->z) * (b->z - a->z) < (ra + rb) * (ra + rb);
}

int MOBYCOLL_TestSpheresWithPrims__FPC6SphereiPC12MobyCollPrimiPC7MATRIX4(
    const Sphere *spheres, int sphereCount, const MobyCollPrim *prim, int count, const float *m)
{
    VEC3 center;
    float scaleSq = m[0] * m[0] + m[1] * m[1] + m[2] * m[2];
    const MobyCollPrim *end = prim + count;

    for (; prim != end; prim++) {
        switch (prim->type) {
        case 0: {
            const float *shape = prim->shape;
            float radius = shape[4] * sqrtf(scaleSq);
            int i;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&center, m, shape);
            for (i = 0; i < sphereCount; i++) {
                if ((unsigned char)TestSphereWithSphere(
                        &spheres[i].pos, spheres[i].radius, &center, radius))
                    return 1;
            }
            break;
        }
        case 4: {
            const float *shape = prim->shape;
            float scale = sqrtf(scaleSq);
            float radius = shape[4] * scale;
            float height = shape[5] * scale;
            int i;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&center, m, shape);
            for (i = 0; i < sphereCount; i++) {
                if (TestSphereWithCapsuleUp__FPC4VEC3fT0ff(
                        &spheres[i].pos, spheres[i].radius, &center, radius, height))
                    return 1;
            }
            break;
        }
        case 5: {
            const float *shape = prim->shape;
            int i;

            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&center, m, shape);
            for (i = 0; i < sphereCount; i++) {
                if ((unsigned char)TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(
                        &spheres[i].pos, spheres[i].radius * spheres[i].radius, &center,
                        shape + 4, m, m + 4, m + 8, scaleSq))
                    return 1;
            }
            break;
        }
        }
    }
    return 0;
}
