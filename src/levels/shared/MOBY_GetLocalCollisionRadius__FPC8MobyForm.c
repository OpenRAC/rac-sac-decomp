/* MOBY_GetLocalCollisionRadius__FPC8MobyForm -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the radius around the origin of the form that holds both of its sphere
 * sets and the box of its collision mesh.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SphereSet {
    unsigned char count; /* 0x00 */
    void *spheres;       /* 0x04 */
} SphereSet;

typedef struct CollisionMesh {
    char pad_00[0x38];
    VEC3 min;            /* 0x38 */
    VEC3 max;            /* 0x44 */
} CollisionMesh;

typedef struct MobyForm {
    char pad_00[0xC];
    SphereSet *spheresA; /* 0x0C */
    SphereSet *spheresB; /* 0x10 */
    CollisionMesh *mesh; /* 0x14 */
} MobyForm;

extern float func_L01_05E138(void *spheres, int count);
extern float sqrtf(float x);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Midpoint(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    out->x = x * 0.5f;
    out->y = y * 0.5f;
    out->z = z * 0.5f;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ void Grow(float *radius, float r)
{
    *radius = *Max(radius, &r);
}

float MOBY_GetLocalCollisionRadius__FPC8MobyForm(const MobyForm *form)
{
    SphereSet *spheresA = form->spheresA;
    SphereSet *spheresB = form->spheresB;
    CollisionMesh *mesh = form->mesh;
    float radius = 0.0f;

    if (spheresA != 0 && spheresA->count != 0) {
        radius = func_L01_05E138(spheresA->spheres, spheresA->count);
    }
    if (spheresB != 0 && spheresB->count != 0) {
        float r = func_L01_05E138(spheresB->spheres, spheresB->count);
        Grow(&radius, r);
    }
    if (mesh != 0) {
        VEC3 center;
        VEC3 extent;
        float r;

        Midpoint(&center, &mesh->min, &mesh->max);
        Subtract(&extent, &center, &mesh->min);
        r = Length(&center) + Length(&extent);
        Grow(&radius, r);
    }
    return radius;
}
