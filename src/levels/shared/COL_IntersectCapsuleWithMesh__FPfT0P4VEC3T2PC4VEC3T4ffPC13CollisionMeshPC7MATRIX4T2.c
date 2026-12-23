/* COL_IntersectCapsuleWithMesh__FPfT0P4VEC3T2PC4VEC3T4ffPC13CollisionMeshPC7MATRIX4T2 -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a capsule against a placed collision mesh. On a hit, returns the normal of
 * the triangle in world space, scaled to unit length.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0DB440.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 MATRIX4;
typedef struct CollisionMesh CollisionMesh;

typedef struct CollisionTriangle {
    char pad_00[8];
    VEC3 normal;                    /* 0x08 */
} CollisionTriangle;

extern float sqrtf(float x);
extern const CollisionTriangle *
COL_IntersectCapsuleWithMeshInternal__FPfN20P4VEC3PC4VEC3T4ffPC13CollisionMeshPC7MATRIX4T3(
    float *result, float *distance, float *time, VEC3 *position, const VEC3 *start,
    const VEC3 *end, float startRadius, float endRadius, const CollisionMesh *mesh,
    const MATRIX4 *matrix, VEC3 *contact);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *v);

int COL_IntersectCapsuleWithMesh__FPfT0P4VEC3T2PC4VEC3T4ffPC13CollisionMeshPC7MATRIX4T2(
    float *distance, float *time, VEC3 *position, VEC3 *normal, const VEC3 *start,
    const VEC3 *end, float startRadius, float endRadius, const CollisionMesh *mesh,
    const MATRIX4 *matrix, VEC3 *contact)
{
    float result[4];
    const CollisionTriangle *triangle;
    float length;
    float scale;

    triangle = COL_IntersectCapsuleWithMeshInternal__FPfN20P4VEC3PC4VEC3T4ffPC13CollisionMeshPC7MATRIX4T3(
        result, distance, time, position, start, end, startRadius, endRadius, mesh, matrix, contact);
    if (triangle == 0) {
        return 0;
    }
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(normal, matrix, &triangle->normal);
    length = sqrtf(normal->x * normal->x + normal->y * normal->y + normal->z * normal->z);
    scale = 1.0f / length;
    normal->x = scale * normal->x;
    normal->y = scale * normal->y;
    normal->z = scale * normal->z;
    return 1;
}
