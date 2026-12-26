/* MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib -- 788 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the nearest contact of a sphere with the level, when that is asked for, and with the objects of
 * the grids whose layer is in the mask. Stores the contact point, the surface normal and what was hit,
 * and returns the distance from the centre to the contact, or the radius when nothing was hit. For an
 * entry of an unknown kind the matrix stays unset, as in the retail code, and nothing uses it then.
 *
 * GetShape and the record of the search are adapted from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_020570.c.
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
    MobyCollPrimList *bulletPrims;  /* 0x10 */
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

typedef struct WorldGridIntersectResult {
    char pad_00[2];
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    void *owner;                    /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct PackedSurfaceInfo {
    unsigned short type;            /* 0x00 */
    unsigned short flags;           /* 0x02 */
} PackedSurfaceInfo;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    PackedSurfaceInfo surface;      /* 0x0C */
    void *owner;                    /* 0x10 */
    int kind;                       /* 0x14 */
} CollSurfaceInfo;

typedef struct Corner {
    VEC3 v;
    float pad;
} Corner;

/* What the search works on. */
typedef struct SphereQuery {
    int unused_00;                  /* unused; the retail frame reserves these 4 bytes */
    float radius;                   /* 0x04 */
    const CollisionMesh *mesh;      /* 0x08 */
    const MobyCollPrimList *prims;  /* 0x0C */
} SphereQuery;

extern const CollisionMesh *G_pPrimaryCollisionMesh;
extern const WorldGridIntersectResult **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *min,
    const VEC3 *max, int include, int exclude);

extern unsigned char COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(
    float *outRadius, VEC3 *outPoint, VEC3 *outNormal, PackedSurfaceInfo *outSurface,
    const VEC3 *center, float radius, const CollisionMesh *mesh, const MATRIX4 *matrix, int flags);

extern int MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    float *outRadius, VEC3 *outPoint, VEC3 *outNormal, const VEC3 *center, float radius,
    const MobyCollPrim *prims, int count, const MATRIX4 *matrix);

extern int COL_IntersectSphereWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshi(
    float *outRadius, VEC3 *outPoint, VEC3 *outNormal, PackedSurfaceInfo *outSurface,
    const VEC3 *center, float radius, const CollisionMesh *mesh, int flags);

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

static __inline__ void SphereBounds(VEC3 *min, VEC3 *max, const VEC3 *center, float radius)
{
    min->x = center->x - radius;
    min->y = center->y - radius;
    min->z = center->z - radius;
    max->x = center->x + radius;
    max->y = center->y + radius;
    max->z = center->z + radius;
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
    case 2:
        layer = ((Moby *)entry->owner)->layer;
        if (layer == 0)
            return 1;
        break;
    case 3:
        layer = ((LargeStatic *)entry->owner)->layer;
        break;
    case 4:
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
    case 2: {
        Moby *moby = entry->owner;
        MobyForm *form = &moby->type->forms[moby->form];

        matrix = &moby->matrix;
        *mesh = form->mesh;
        *prims = form->prims;
        break;
    }
    case 3: {
        LargeStatic *large = entry->owner;

        matrix = &large->matrix;
        *mesh = large->type->mesh;
        *prims = 0;
        break;
    }
    case 4: {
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

float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *outPoint, CollSurfaceInfo *outInfo,
    const VEC3 *center, float radius, int include, int exclude, int flags, unsigned int layers, int testWorld)
{
    Corner corners[2];
    SphereQuery query;
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    int count;

    query.radius = radius;
    if (testWorld) {
        if (COL_IntersectSphereWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshi(
                &query.radius, outPoint, &outInfo->normal, &outInfo->surface, center, query.radius, G_pPrimaryCollisionMesh, flags))
            outInfo->kind = 1;
    }
    SphereBounds(&corners[0].v, &corners[1].v, center, query.radius);
    count = GatherBox(&corners[0].v, &corners[1].v, include, exclude) - g_dynaGridResults;
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        const WorldGridIntersectResult *entry = *it;

        if (IsInLayers(entry, layers)) {
            const CollisionMesh **mesh = &query.mesh;
            const MobyCollPrimList **prims = &query.prims;
            const MATRIX4 *matrix = GetShape(entry, mesh, prims);

            if (query.mesh != 0) {
                if (COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(
                        &query.radius, outPoint, &outInfo->normal, &outInfo->surface, center, query.radius, query.mesh, matrix, flags)) {
                    outInfo->kind = entry->kind;
                    outInfo->owner = entry->owner;
                }
            } else if (query.prims != 0) {
                if (MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
                        &query.radius, outPoint, &outInfo->normal, center, query.radius, query.prims->prims, query.prims->count, matrix)) {
                    outInfo->kind = entry->kind;
                    outInfo->owner = entry->owner;
                    outInfo->surface.type = 0;
                    outInfo->surface.flags = 0;
                }
            }
        }
    }
    return query.radius;
}
