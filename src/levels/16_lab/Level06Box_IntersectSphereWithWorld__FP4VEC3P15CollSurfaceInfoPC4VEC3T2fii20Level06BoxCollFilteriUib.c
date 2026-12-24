/* Level06Box_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3T2fii20Level06BoxCollFilteriUib -- 1176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a sphere around a box against the world mesh and against every object the
 * dynamic grids return near it, keeping the closest contact that the box filter
 * accepts. Returns the remaining radius and fills in the contact surface.
 * The retail code also works out the two corners of the box around the sphere
 * and never reads them; the computation is kept. For an entry of an unknown kind
 * it leaves the matrix unset, and nothing uses the matrix then.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

typedef struct CollisionMesh CollisionMesh;
typedef struct MobyCollPrim MobyCollPrim;

typedef struct MobyCollPrimList {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    MobyCollPrim *prims;            /* 0x04 */
} MobyCollPrimList;

typedef struct MobyForm {
    char pad_00[0xC];
    MobyCollPrimList *prims;        /* 0x0C */
    char pad_10[4];
    CollisionMesh *mesh;            /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x36];
    unsigned char layer;            /* 0x7B */
} Moby;

typedef struct StaticType {
    char pad_00[8];
    CollisionMesh *mesh;            /* 0x08 */
} StaticType;

/* The two kinds of fixed scenery the grids hold. */
typedef struct LargeStatic {
    MATRIX4 matrix;                 /* 0x00 */
    StaticType *type;               /* 0x40 */
    char pad_44[0x1C];
    unsigned char layer;            /* 0x60 */
} LargeStatic;

typedef struct SmallStatic {
    MATRIX4 matrix;                 /* 0x00 */
    StaticType *type;               /* 0x40 */
    char pad_44[0xE];
    unsigned char layer;            /* 0x52 */
} SmallStatic;

enum { GRID_MOBY = 2, GRID_LARGE_STATIC = 3, GRID_SMALL_STATIC = 4 };

typedef struct WorldGridIntersectResult {
    char pad_00[2];
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    void *owner;                    /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

/* A box to look up in the grids. */
typedef struct GridQuery {
    VEC3 min;                       /* 0x00 */
    float pad_0C;
    VEC3 max;                       /* 0x10 */
    float pad_1C;
    char pad_20[0x10];
} GridQuery;

typedef struct PackedSurfaceInfo {
    unsigned short type;            /* 0x00 */
    unsigned short flags;           /* 0x02 */
} PackedSurfaceInfo;

typedef struct CollSurfaceInfo {
    VEC3 point;                     /* 0x00 */
    PackedSurfaceInfo surface;      /* 0x0C */
    void *owner;                    /* 0x10 */
    int kind;                       /* 0x14 */
} CollSurfaceInfo;

/* Where the sphere ends up when it touches something. */
typedef struct SphereContact {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[0x24];
} SphereContact;

extern const CollisionMesh *G_pPrimaryCollisionMesh;
extern const WorldGridIntersectResult **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *min,
    const VEC3 *max, int include, int exclude);
extern int Level06Box_IntersectSphereWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4fPC13CollisionMesh20Level06BoxCollFilteri(
    float *outRadius, VEC3 *outPos, VEC3 *outPoint, PackedSurfaceInfo *outSurface,
    const VEC3 *center, const VEC3 *extents, float radius, const CollisionMesh *mesh, int filter,
    int flags);
extern int COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(
    float *outRadius, VEC3 *outPos, VEC3 *outPoint, PackedSurfaceInfo *outSurface,
    const VEC3 *center, float radius, const CollisionMesh *mesh, const MATRIX4 *matrix, int flags);
extern int MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    float *outRadius, VEC3 *outPos, VEC3 *outPoint, const VEC3 *center, float radius,
    const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern int Level06Box_CollHelper__FPC4VEC3N3020Level06BoxCollFilter(
    const VEC3 *pos, const VEC3 *point, const VEC3 *center, const VEC3 *extents, int filter);

static __inline__ void VecCopy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void VecAdd(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VecSub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Collects what both grids hold in a box; returns the end of the results. */
static __inline__ const WorldGridIntersectResult **GatherBox(const VEC3 *min, const VEC3 *max,
                                                             int include, int exclude)
{
    const WorldGridIntersectResult **out = g_dynaGridResults;
    WorldGrid *grid = G_dynaGrid;

    do {
        out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
            out, grid, min, max, include, exclude);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return out;
}

static __inline__ const WorldGridIntersectResult **GatherSphere(const VEC3 *center, float radius,
                                                                int include, int exclude)
{
    GridQuery query;

    query.min.x = center->x - radius;
    query.min.y = center->y - radius;
    query.min.z = center->z - radius;
    query.max.x = center->x + radius;
    query.max.y = center->y + radius;
    query.max.z = center->z + radius;
    return GatherBox(&query.min, &query.max, include, exclude);
}

/* An empty mask, or a moby without a layer, lets the object through. */
static __inline__ unsigned char IsInLayers(const WorldGridIntersectResult *entry,
                                           unsigned int layers)
{
    unsigned int layer;
    unsigned int bit;

    if (layers == 0)
        return 1;
    switch (entry->kind) {
    case GRID_MOBY:
        layer = ((Moby *)entry->owner)->layer;
        if (layer == 0)
            return 1;
        break;
    case GRID_LARGE_STATIC:
        layer = ((LargeStatic *)entry->owner)->layer;
        break;
    case GRID_SMALL_STATIC:
        layer = ((SmallStatic *)entry->owner)->layer;
        break;
    default:
        return 0;
    }
    bit = 1 << layer;
    return (layers & bit) != 0;
}

/* Finds the collision shape of an entry, a mesh or a list of primitives, and its matrix. */
static __inline__ const MATRIX4 *GetShape(const WorldGridIntersectResult *entry,
                                          const CollisionMesh **mesh,
                                          const MobyCollPrimList **prims)
{
    const MATRIX4 *matrix;

    switch (entry->kind) {
    case GRID_MOBY: {
        Moby *moby = entry->owner;
        MobyForm *form = &moby->type->forms[moby->form];

        matrix = &moby->matrix;
        *mesh = form->mesh;
        *prims = form->prims;
        break;
    }
    case GRID_LARGE_STATIC: {
        LargeStatic *large = entry->owner;

        matrix = &large->matrix;
        *mesh = large->type->mesh;
        *prims = 0;
        break;
    }
    case GRID_SMALL_STATIC: {
        SmallStatic *small = entry->owner;

        matrix = &small->matrix;
        *mesh = small->type->mesh;
        *prims = 0;
        break;
    }
    default:
        *mesh = 0;
        *prims = 0;
        break;
    }
    return matrix;
}

float Level06Box_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3T2fii20Level06BoxCollFilteriUib(
    VEC3 *outPos, CollSurfaceInfo *outInfo, const VEC3 *center, const VEC3 *extents, float radius,
    int include, int exclude, int filter, int flags, unsigned int layers, unsigned char testWorld)
{
    VEC3 boxMin;
    VEC3 boxMax;
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    int count;

    VecSub(&boxMin, center, extents);
    VecAdd(&boxMax, center, extents);
    if (testWorld) {
        if (Level06Box_IntersectSphereWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4fPC13CollisionMesh20Level06BoxCollFilteri(
                &radius, outPos, &outInfo->point, &outInfo->surface, center, extents, radius,
                G_pPrimaryCollisionMesh, filter, flags))
            outInfo->kind = 1;
    }

    count = GatherSphere(center, radius, include, exclude) - g_dynaGridResults;
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        const WorldGridIntersectResult *entry = *it;

        if (IsInLayers(entry, layers)) {
            SphereContact contact;
            CollSurfaceInfo info;
            const CollisionMesh *mesh;
            const MobyCollPrimList *prims;
            float hitRadius = radius;
            const MATRIX4 *matrix = GetShape(entry, &mesh, &prims);

            if (mesh != 0) {
                if (COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(
                        &hitRadius, &contact.pos, &info.point, &info.surface, center, hitRadius, mesh,
                        matrix, flags)
                    && Level06Box_CollHelper__FPC4VEC3N3020Level06BoxCollFilter(
                        &contact.pos, &info.point, center, extents, filter)) {
                    if (entry->kind != GRID_MOBY
                        || ((Moby *)entry->owner)->type->id == 0x1BC76FC1) {
                        outInfo->kind = entry->kind;
                        outInfo->owner = entry->owner;
                        outInfo->surface = info.surface;
                        VecCopy(&outInfo->point, &info.point);
                        VecCopy(outPos, &contact.pos);
                        radius = hitRadius;
                    }
                }
            } else if (prims != 0) {
                if (MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
                        &hitRadius, &contact.pos, &info.point, center, hitRadius, prims->prims,
                        prims->count, matrix)
                    && Level06Box_CollHelper__FPC4VEC3N3020Level06BoxCollFilter(
                        &contact.pos, &info.point, center, extents, filter)) {
                    if (entry->kind != GRID_MOBY
                        || ((Moby *)entry->owner)->type->id == 0x1BC76FC1) {
                        outInfo->kind = entry->kind;
                        outInfo->owner = entry->owner;
                        VecCopy(&outInfo->point, &info.point);
                        outInfo->surface.type = 0;
                        outInfo->surface.flags = 0;
                        VecCopy(outPos, &contact.pos);
                        radius = hitRadius;
                    }
                }
            }
        }
    }
    return radius;
}
