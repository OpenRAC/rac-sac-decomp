/* MobyUtil_IsShotClear__FPC4VEC3T0fb -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a shot of the given radius can go from one point to another: neither the
 * world nor any object may be in the way, except for objects whose class lets shots through.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ObjectClass {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} ObjectClass;

typedef struct MobyType {
    char pad_00[0x10];
    ObjectClass *info;              /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
} Moby;

typedef struct PackedSurfaceInfo {
    int value;
} PackedSurfaceInfo;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    PackedSurfaceInfo surface;      /* 0x0C */
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

struct CollisionMesh;

extern struct CollisionMesh *G_pPrimaryCollisionMesh;
extern int COL_CollideRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshi(
    float *t, VEC3 *normal, PackedSurfaceInfo *surface, const VEC3 *start, const VEC3 *end, float radius,
    const struct CollisionMesh *mesh, int flags);
extern int MOBYCOLL_CollideRayWithGrid__FP15CollSurfaceInfoiPC4VEC3T2fiiUi(
    CollSurfaceInfo *hits, int maxHits, const VEC3 *start, const VEC3 *end, float radius,
    int flags, int unused, unsigned int mask);

static __inline__ int BlocksShot(const CollSurfaceInfo *hit)
{
    int blocks = 0;

    if (hit->type != 2 || !(hit->moby->type->info->flags & 0x800))
        blocks = 1;
    return blocks;
}

int MobyUtil_IsShotClear__FPC4VEC3T0fb(const VEC3 *start, const VEC3 *end, float radius, int wide)
{
    CollSurfaceInfo hits[16];
    float t;
    int flags = wide ? 0x868 : 0x68;
    int count;
    int i;

    if (COL_CollideRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshi(
            &t, &hits[0].normal, &hits[0].surface, start, end, radius, G_pPrimaryCollisionMesh, 0))
        return 0;
    count = MOBYCOLL_CollideRayWithGrid__FP15CollSurfaceInfoiPC4VEC3T2fiiUi(hits, 16, start, end, radius, flags, 0, 0);
    if (count == 0)
        return 1;
    for (i = 0; i < count; i++) {
        unsigned char blocked = BlocksShot(&hits[i]);

        if (blocked)
            return 0;
    }
    return 1;
}
