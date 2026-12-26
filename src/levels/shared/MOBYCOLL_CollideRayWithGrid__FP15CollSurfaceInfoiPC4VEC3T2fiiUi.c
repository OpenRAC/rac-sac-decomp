/* MOBYCOLL_CollideRayWithGrid__FP15CollSurfaceInfoiPC4VEC3T2fiiUi -- 728 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the objects of the grids that a ray meets and whose layer is in the mask, until the list is full.
 * Every hit shortens the ray for the next object. Returns how many were stored.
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
    VEC3 point;                     /* 0x00 */
    PackedSurfaceInfo surface;      /* 0x0C */
    void *owner;                    /* 0x10 */
    int kind;                       /* 0x14 */
} CollSurfaceInfo;

/* What the search works on. The first field is not used; only the retail stack frame shows it. */
typedef struct RayQuery {
    int field_00;
    const CollisionMesh *mesh;
    const MobyCollPrimList *prims;
    float t;                        /* where the ray stops */
} RayQuery;

extern const WorldGridIntersectResult **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];

extern int COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC7MATRIX4i(
    float *t, VEC3 *outPoint, PackedSurfaceInfo *outSurface, const VEC3 *start, const VEC3 *dir, float length,
    const CollisionMesh *mesh, const MATRIX4 *matrix, int flags);

extern int MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(
    float *t, VEC3 *outPoint, const VEC3 *start, const VEC3 *dir, float length, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);

extern int WORLDGRID_IntersectRay__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2fii(
    const WorldGridIntersectResult **out, const WorldGrid *grid, const VEC3 *start, const VEC3 *dir, float length, int include, int exclude);

/* Collects what both grids hold along a ray, and returns the end of the list. */
static __inline__ const WorldGridIntersectResult **GatherRay(const VEC3 *start, const VEC3 *dir, const float *length, int include, int exclude)
{
    const WorldGridIntersectResult **cur = g_dynaGridResults;
    const WorldGrid *grid = G_dynaGrid;

    do {
        cur += WORLDGRID_IntersectRay__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2fii(cur, grid, start, dir, *length, include, exclude);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return cur;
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

/* Finds the collision shape of an entry, a mesh or a list of primitives, and its matrix. The two kinds of
   scenery are tested apart although both take the same fields. For an unknown kind the retail code leaves
   the matrix unset, and nothing uses it then, because both shapes are zero. */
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

int MOBYCOLL_CollideRayWithGrid__FP15CollSurfaceInfoiPC4VEC3T2fiiUi(CollSurfaceInfo *outInfos, int limit, const VEC3 *start,
    const VEC3 *dir, float length, int include, int exclude, unsigned int layers)
{
    RayQuery query;
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    int count;
    int found = 0;

    query.t = length;
    count = GatherRay(start, dir, &query.t, include, exclude) - g_dynaGridResults;
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        const WorldGridIntersectResult *entry = *it;

        if (IsInLayers(entry, layers)) {
            const CollisionMesh **mesh = &query.mesh;
            const MobyCollPrimList **prims = &query.prims;
            const MATRIX4 *matrix = GetShape(entry, mesh, prims);
            CollSurfaceInfo *info;

            info = &outInfos[found];
            if (query.mesh != 0) {
                if (COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC7MATRIX4i(
                        &query.t, &info->point, &info->surface, start, dir, query.t, query.mesh, matrix, 0)) {
                    info->kind = entry->kind;
                    info->owner = entry->owner;
                    if (++found >= limit)
                        return found;
                }
            } else if (query.prims != 0) {
                float length = query.t;

                if (MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(
                        &query.t, &info->point, start, dir,length, query.prims->prims, query.prims->count, matrix)) {
                    info->kind = entry->kind;
                    info->owner = entry->owner;
                    info->surface.type = 0;
                    info->surface.flags = 0;
                    if (++found >= limit)
                        return found;
                }
            }
        }
    }
    return found;
}
