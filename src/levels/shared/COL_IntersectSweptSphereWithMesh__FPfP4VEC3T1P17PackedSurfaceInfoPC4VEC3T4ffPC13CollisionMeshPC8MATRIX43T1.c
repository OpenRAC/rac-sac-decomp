/* COL_IntersectSweptSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T1 -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps a sphere against a placed collision mesh. On a hit, returns the normal of
 * the triangle in world space, scaled to unit length.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX43 MATRIX43;
typedef struct PackedSurfaceInfo PackedSurfaceInfo;
typedef struct CollisionMesh CollisionMesh;

typedef struct CollisionTriangle {
    char pad_00[8];
    VEC3 normal;                    /* 0x08 */
} CollisionTriangle;

extern float sqrtf(float x);

extern const CollisionTriangle *
COL_IntersectSweptSphereWithMeshInternal__FPfT0P4VEC3P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T2(
    float *distance, float *time, VEC3 *position, PackedSurfaceInfo *surface, const VEC3 *start,
    const VEC3 *end, float startRadius, float endRadius, const CollisionMesh *mesh,
    const MATRIX43 *matrix, VEC3 *contact);

extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX43 *matrix,
                                                     const VEC3 *v);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

int COL_IntersectSweptSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T1(
    float *time, VEC3 *position, VEC3 *normal, PackedSurfaceInfo *surface, const VEC3 *start,
    const VEC3 *end, float startRadius, float endRadius, const CollisionMesh *mesh,
    const MATRIX43 *matrix, VEC3 *contact)
{
    float distance[4];
    const CollisionTriangle *triangle;

    triangle = COL_IntersectSweptSphereWithMeshInternal__FPfT0P4VEC3P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T2(
        distance, time, position, surface, start, end, startRadius, endRadius, mesh, matrix, contact);
    if (triangle == 0)
        return 0;
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(normal, matrix, &triangle->normal);
    Scale(normal, 1.0f / Length(normal), normal);
    return 1;
}
