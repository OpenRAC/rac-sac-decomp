/* GCSWORLD_TestTieWithSphereCallback__FPC17GCSWORLD_ColliderPC4VEC3f -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a sphere against a tie's bounding box and, when they touch,
 * against its collision mesh.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSASTEROID_TestMeshWithSphereCallback__FPC17GCSWORLD_ColliderPC4VEC3f.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct CollisionMesh {
    char pad_00[0x38];
    VEC3 mins;                              /* 0x38 */
    VEC3 maxs;                              /* 0x44 */
} CollisionMesh;

typedef struct PackedSurfaceInfo {
    unsigned short flags;
    unsigned short field_02;
} PackedSurfaceInfo;

typedef struct GCSWORLD_Tie {
    MATRIX43 matrix;                        /* 0x00 */
    char pad_30[0x28];
    const CollisionMesh *mesh;              /* 0x58 */
    char collider[1];                       /* 0x5C */
} GCSWORLD_Tie;

extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern int TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(const VEC3 *point, float radius_squared,
    const VEC3 *center, const VEC3 *half, const VEC3 *axis_x, const VEC3 *axis_y, const VEC3 *axis_z, float scale_squared);
extern unsigned char COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC8MATRIX43i(
    float *distance, VEC3 *position, VEC3 *normal, PackedSurfaceInfo *surface, const VEC3 *point, float radius,
    const CollisionMesh *mesh, const MATRIX43 *matrix, int excluded);

static __inline__ void VEC_Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float VEC_LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Tests a sphere against a box of the matrix's local space. */
static __inline__ int TestBoxWithSphere(const VEC3 *mins, const VEC3 *maxs, const MATRIX43 *matrix,
    const VEC3 *point, float radius_squared, float scale_squared)
{
    VEC3 center;
    VEC3 half;
    VEC3 world;

    VEC_Set(&center, (mins->x + maxs->x) * 0.5f, (mins->y + maxs->y) * 0.5f, (mins->z + maxs->z) * 0.5f);
    VEC_Sub(&half, &center, mins);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&world, matrix, &center);
    return (unsigned char)TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(point, radius_squared, &world, &half,
        &matrix->row[0], &matrix->row[1], &matrix->row[2], scale_squared);
}

/* Tests a sphere against a mesh when only the answer matters. */
static __inline__ int TestMeshWithSphere(const CollisionMesh *mesh, const MATRIX43 *matrix,
    const VEC3 *point, float radius)
{
    VEC3 position;
    VEC3 normal;
    PackedSurfaceInfo surface;
    float distance;

    return COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC8MATRIX43i(
        &distance, &position, &normal, &surface, point, radius, mesh, matrix, 0);
}

unsigned char GCSWORLD_TestTieWithSphereCallback__FPC17GCSWORLD_ColliderPC4VEC3f(const char *member, const VEC3 *point, float radius)
{
    const GCSWORLD_Tie *tie = (const GCSWORLD_Tie *)(member - 0x5C);
    const MATRIX43 *matrix = &tie->matrix;
    const CollisionMesh *mesh = tie->mesh;
    int touches;

    if (TestBoxWithSphere(&mesh->mins, &mesh->maxs, matrix, point, radius * radius,
            VEC_LengthSquared(&matrix->row[2])) == 0) {
        touches = 0;
    } else {
        touches = TestMeshWithSphere(mesh, matrix, point, radius);
    }
    return touches;
}
