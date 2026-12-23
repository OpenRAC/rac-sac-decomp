/* GCSASTEROID_IntersectMeshWithSphereCallback__FPfP4VEC3T1PC17GCSWORLD_ColliderPC4VEC3f -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a sphere against an asteroid's oriented bounding box and, when that
 * hits, intersects it with the asteroid's collision mesh.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct CollisionMesh {
    char pad_00[0x38];
    VEC3 mins;                      /* 0x38 */
    VEC3 maxs;                      /* 0x44 */
} CollisionMesh;

typedef struct PackedSurfaceInfo {
    int words[4];
} PackedSurfaceInfo;

typedef struct Owner {
    MATRIX43 matrix;                /* 0x00 */
    char pad_30[0x1C];
    CollisionMesh *mesh;            /* 0x4C */
} Owner;

struct GCSWORLD_Collider;

extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern int TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(const VEC3 *sphere, float radius_squared,
                       const VEC3 *center, const VEC3 *extents, const VEC3 *axis_x,
                       const VEC3 *axis_y, const VEC3 *axis_z, float scale_squared);
extern int COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC8MATRIX43i(
                       float *distance, VEC3 *point, VEC3 *normal, PackedSurfaceInfo *surface, const VEC3 *sphere,
                       float radius, const CollisionMesh *mesh, const MATRIX43 *matrix, int flags);

static __inline__ void Midpoint(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = (a->x + b->x) * 0.5f;
    float y = (a->y + b->y) * 0.5f;
    float z = (a->z + b->z) * 0.5f;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ unsigned char TestBoxWithSphere(const CollisionMesh *mesh, const MATRIX43 *matrix,
                                                  const VEC3 *sphere, float radius_squared)
{
    VEC3 center;
    VEC3 extents;
    VEC3 world_center;
    float scale_squared;

    scale_squared = LengthSquared(&matrix->row[2]);
    Midpoint(&center, &mesh->mins, &mesh->maxs);
    Subtract(&extents, &center, &mesh->mins);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&world_center, matrix, &center);
    return TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(sphere, radius_squared, &world_center, &extents,
            &matrix->row[0], &matrix->row[1], &matrix->row[2], scale_squared);
}

unsigned char GCSASTEROID_IntersectMeshWithSphereCallback__FPfP4VEC3T1PC17GCSWORLD_ColliderPC4VEC3f(
    float *distance, VEC3 *point, VEC3 *normal, const struct GCSWORLD_Collider *collider,
    const VEC3 *sphere, float radius)
{
    Owner *owner = (Owner *)((char *)collider - 0x50);
    CollisionMesh *mesh = owner->mesh;
    unsigned char touches_box;
    int hit;

    touches_box = TestBoxWithSphere(mesh, &owner->matrix, sphere, radius * radius);
    if (touches_box == 0) {
        hit = 0;
    } else {
        PackedSurfaceInfo surface;

        hit = COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC8MATRIX43i(
            distance, point, normal, &surface, sphere, radius, mesh, &owner->matrix, 0);
    }
    return hit;
}
