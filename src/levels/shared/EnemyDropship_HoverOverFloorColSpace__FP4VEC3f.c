/* EnemyDropship_HoverOverFloorColSpace__FP4VEC3f -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises or lowers a position in collision space until it hovers at the given height
 * over the floor; returns 0 when there is no floor below. The normal and the
 * surface of the hit are not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct PackedSurfaceInfo { int data[4]; } PackedSurfaceInfo;
struct CollisionMesh;

typedef struct CollisionMeshRef { const struct CollisionMesh *mesh; } CollisionMeshRef;

extern CollisionMeshRef G_pPrimaryCollisionMesh;
extern int COL_CollideDownRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3PC13CollisionMesh(float *depth, VEC3 *normal, PackedSurfaceInfo *surface, const VEC3 *start, const struct CollisionMesh *mesh);

int EnemyDropship_HoverOverFloorColSpace__FP4VEC3f(VEC3 *pos, float height)
{
    PackedSurfaceInfo surface;
    VEC3 normal;
    float depth = 2.0f;

    pos->y += 1.0f - height;
    if (COL_CollideDownRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3PC13CollisionMesh(&depth, &normal, &surface, pos, G_pPrimaryCollisionMesh.mesh)) {
        pos->y += height - depth;
        return 1;
    }
    return 0;
}
