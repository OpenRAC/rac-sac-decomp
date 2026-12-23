/* GCSCORVETTE_IntersectMeshWithSphereCallback__FPfP4VEC3T1PC17GCSWORLD_ColliderPC4VEC3f -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests the sphere against the corvette's oriented bounding box and, when
 * that passes, intersects it with the collision mesh.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 row[4];
} MATRIX43;

typedef struct {
    char pad_00[0x38];
    VEC3 mins;                  /* 0x38 */
    VEC3 maxs;                  /* 0x44 */
} CollisionMesh;

typedef struct {
    int word[4];
} PackedSurfaceInfo;

extern CollisionMesh *D_L24_003A43F4;

extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern int TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(const VEC3 *sphere, float radius_squared, const VEC3 *center, const VEC3 *extent, const VEC3 *axis_x, const VEC3 *axis_y, const VEC3 *axis_z, float scale_squared);
extern int COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC8MATRIX43i(float *depth, VEC3 *point, VEC3 *normal, PackedSurfaceInfo *surface, const VEC3 *sphere, float radius, const CollisionMesh *mesh, const MATRIX43 *mtx, int flags);

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ int SphereOverlapsBox(const VEC3 *sphere, float radius_squared, const VEC3 *mins, const VEC3 *maxs, const MATRIX43 *mtx)
{
    VEC3 center;
    VEC3 extent;
    VEC3 world;
    float scale_squared;

    scale_squared = LengthSquared(&mtx->row[2]);
    Set(&center, (mins->x + maxs->x) * 0.5f, (mins->y + maxs->y) * 0.5f, (mins->z + maxs->z) * 0.5f);
    extent.x = center.x - mins->x;
    extent.y = center.y - mins->y;
    extent.z = center.z - mins->z;
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&world, mtx, &center);
    return TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(sphere, radius_squared, &world, &extent, &mtx->row[0], &mtx->row[1], &mtx->row[2], scale_squared);
}

unsigned char GCSCORVETTE_IntersectMeshWithSphereCallback__FPfP4VEC3T1PC17GCSWORLD_ColliderPC4VEC3f(
    float *depth, VEC3 *point, VEC3 *normal, const char *collider, const VEC3 *sphere, float radius)
{
    const CollisionMesh *mesh = D_L24_003A43F4;
    const MATRIX43 *mtx = (const MATRIX43 *)(collider - 0x368);
    unsigned char overlap;
    int hit;

    overlap = SphereOverlapsBox(sphere, radius * radius, &mesh->mins, &mesh->maxs, mtx);
    if (overlap == 0) {
        hit = 0;
    } else {
        PackedSurfaceInfo surface;

        hit = COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC8MATRIX43i(depth, point, normal, &surface, sphere, radius, mesh, mtx, 0);
    }
    return hit;
}
