/* MOBYCOLL_CollideRayWithWorld__FUiPfP15CollSurfaceInfoPC4VEC3T3fiiiUi -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Intersects a ray with the world mesh and then with the objects in the grid;
 * reports the nearest hit and its surface.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct CollisionMesh CollisionMesh;

typedef struct {
    short unk_00;
    short unk_02;
} PackedSurfaceInfo;

typedef struct {
    VEC3 pos;                   /* 0x00 */
    PackedSurfaceInfo surface;  /* 0x0C */
    void *object;               /* 0x10 */
    int kind;                   /* 0x14 */
} CollSurfaceInfo;

extern CollisionMesh *G_pPrimaryCollisionMesh;
extern int COL_CollideRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshi(float *dist, VEC3 *pos, PackedSurfaceInfo *surface, const VEC3 *start, const VEC3 *end, float length, const CollisionMesh *mesh, int flags);
extern int MOBYCOLL_CollideRayWithGrid__FUiPfP15CollSurfaceInfoPC4VEC3T3fiiiUi(unsigned int group, float *outDist, CollSurfaceInfo *info, const VEC3 *start, const VEC3 *end, float dist, int a, int b, int flags, unsigned int mask);

int MOBYCOLL_CollideRayWithWorld__FUiPfP15CollSurfaceInfoPC4VEC3T3fiiiUi(unsigned int group, float *outDist, CollSurfaceInfo *info, const VEC3 *start, const VEC3 *end, float dist, int a, int b, int flags, unsigned int mask)
{
    int worldHit = 0;
    int gridHit;

    if (COL_CollideRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshi(&dist, &info->pos, &info->surface, start, end, dist, G_pPrimaryCollisionMesh, flags)) {
        worldHit = 1;
        info->kind = 1;
    }
    gridHit = MOBYCOLL_CollideRayWithGrid__FUiPfP15CollSurfaceInfoPC4VEC3T3fiiiUi(group, outDist, info, start, end, dist, a, b, flags, mask) != 0;
    return gridHit | worldHit;
}
