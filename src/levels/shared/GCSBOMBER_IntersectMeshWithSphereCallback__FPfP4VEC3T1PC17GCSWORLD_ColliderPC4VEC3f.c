/* GCSBOMBER_IntersectMeshWithSphereCallback__FPfP4VEC3T1PC17GCSWORLD_ColliderPC4VEC3f -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a sphere against the bomber's oriented collision box and, when they
 * touch, intersects it with the bomber's collision mesh.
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
    int words[4];
} PackedSurfaceInfo;

extern CollisionMesh *D_L24_003A43AC;

extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern int TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(const VEC3 *point, float radius_squared,
                       const VEC3 *center, const VEC3 *extent, const VEC3 *axis_x,
                       const VEC3 *axis_y, const VEC3 *axis_z, float scale_squared);
extern int COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC8MATRIX43i(
                       float *distance, VEC3 *point, VEC3 *normal, PackedSurfaceInfo *info,
                       const VEC3 *center, float radius, const CollisionMesh *mesh,
                       const MATRIX43 *matrix, int flags);

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ int TestSphereWithBox(const VEC3 *point, float radius_squared, float scale_squared,
                       const VEC3 *mins, const VEC3 *maxs, const MATRIX43 *matrix)
{
    VEC3 center;
    VEC3 extent;
    VEC3 world;
    float x = (mins->x + maxs->x) * 0.5f;
    float y = (mins->y + maxs->y) * 0.5f;
    float z = (mins->z + maxs->z) * 0.5f;

    center.x = x;
    center.y = y;
    center.z = z;
    extent.x = center.x - mins->x;
    extent.y = center.y - mins->y;
    extent.z = center.z - mins->z;
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&world, matrix, &center);
    return TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(point, radius_squared, &world, &extent,
                       &matrix->row[0], &matrix->row[1], &matrix->row[2], scale_squared);
}

unsigned char GCSBOMBER_IntersectMeshWithSphereCallback__FPfP4VEC3T1PC17GCSWORLD_ColliderPC4VEC3f(
    float *distance, VEC3 *point, VEC3 *normal, char *collider, const VEC3 *center, float radius)
{
    const MATRIX43 *matrix = (const MATRIX43 *)(collider - 0x180);
    CollisionMesh *mesh = D_L24_003A43AC;
    unsigned char touches;
    int hit;

    touches = TestSphereWithBox(center, radius * radius, LengthSquared(&matrix->row[2]),
                                &mesh->mins, &mesh->maxs, matrix);
    if (touches == 0) {
        hit = 0;
    } else {
        PackedSurfaceInfo info;

        hit = COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC8MATRIX43i(
            distance, point, normal, &info, center, radius, mesh, matrix, 0);
    }
    return hit;
}
