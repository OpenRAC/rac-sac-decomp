/* MOBY_GetLocalCollisionSphere__FP6SpherePC8MobyForm -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds one sphere, in the space of the form, around both of its sphere sets and
 * the box of its collision mesh. Returns whether the form has any of them.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Sphere {
    VEC3 pos;     /* 0x00 */
    float radius; /* 0x0C */
} Sphere;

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

extern void func_L01_05E698(Sphere *out, void *spheres, int count);
extern void func_L01_05E370(Sphere *sphere, const VEC3 *pos, float radius);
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

int MOBY_GetLocalCollisionSphere__FP6SpherePC8MobyForm(Sphere *out, const MobyForm *form)
{
    SphereSet *spheresA = form->spheresA;
    SphereSet *spheresB = form->spheresB;
    CollisionMesh *mesh = form->mesh;
    int found = 0;

    if (spheresA != 0 && spheresA->count != 0) {
        func_L01_05E698(out, spheresA->spheres, spheresA->count);
        found = 1;
    }
    if (spheresB != 0 && spheresB->count != 0) {
        if (found) {
            Sphere other;

            func_L01_05E698(&other, spheresB->spheres, spheresB->count);
            func_L01_05E370(out, &other.pos, other.radius);
        } else {
            func_L01_05E698(out, spheresB->spheres, spheresB->count);
            found = 1;
        }
    }
    if (mesh != 0) {
        VEC3 center;
        VEC3 extent;
        float radius;

        Midpoint(&center, &mesh->min, &mesh->max);
        Subtract(&extent, &center, &mesh->min);
        radius = Length(&center) + Length(&extent);
        if (found) {
            func_L01_05E370(out, &center, radius);
        } else {
            out->pos = center;
            out->radius = radius;
            found = 1;
        }
    }
    return found;
}
