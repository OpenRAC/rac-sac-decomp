/* MOBYCOLL_CollideDownRayWithWorldFloor__FPfP15CollSurfaceInfoPC4VEC3ffii -- 636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a ray straight down against the floor of the level mesh, then against
 * the mesh or the primitives of every moby and link found near the ray. The
 * nearest hit fills the surface record and the depth; returns 1 on a hit.
 * Link types 3 and 4 are tested apart although both take the mesh of the moby,
 * so two cases have the same body, as in the original. The original also leaves
 * the moby unset for any other link type; it is not used then, because neither
 * a mesh nor primitives are given.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_020570.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct PrimList {
    unsigned char count; /* 0x00 */
    char pad_01[3];
    void *prims;         /* 0x04 */
} PrimList;

typedef struct MobyForm {
    char pad_00[0xC];
    PrimList *prims;     /* 0x0C */
    int unk_10;
    void *mesh;          /* 0x14 */
    char pad_18[0x34 - 0x18];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;     /* 0x04 */
    void *mesh;          /* 0x08 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;      /* 0x40 */
    unsigned char form;  /* 0x44 */
} Moby;

typedef struct GridLink {
    char pad_00[2];
    unsigned char type;  /* 0x02 */
    char pad_03;
    Moby *moby;          /* 0x04 */
} GridLink;

typedef struct CollSurfaceInfo {
    VEC3 normal;         /* 0x00 */
    short surface[2];    /* 0x0C */
    Moby *moby;          /* 0x10 */
    int type;            /* 0x14 */
} CollSurfaceInfo;

typedef struct FloorQuery {
    int unk_00;
    float depth;         /* 0x04 */
    void *mesh;          /* 0x08 */
    PrimList *prims;     /* 0x0C */
} FloorQuery;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern GridLink **g_dynaGridResults;
extern void *G_pPrimaryCollisionMesh;

extern int COL_CollideDownRayWithWorldMeshFloor__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3fPC13CollisionMesh(float *depth, VEC3 *normal, short *surface, const VEC3 *pos, float radius, const void *mesh);
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(GridLink **results, const WorldGrid *grid, const VEC4 *lo, const VEC3 *hi, int a, int b);
extern int COL_CollideDownRayWithMeshFloor__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4(float *depth, VEC3 *normal, short *surface, const VEC3 *pos, float radius, const void *mesh, const Moby *moby);
extern int MOBYCOLL_CollideDownRayWithPrims__FPfP4VEC3PC4VEC3PC12MobyCollPrimiPC7MATRIX4(float *depth, VEC3 *normal, const VEC3 *pos, const void *prims, int count, const Moby *moby);

static __inline__ void SetBelow(VEC4 *out, const VEC3 *pos, float depth)
{
    out->x = pos->x;
    out->y = pos->y - depth;
    out->z = pos->z;
}

static __inline__ Moby *GetCollision(GridLink *link, void **mesh, PrimList **prims)
{
    Moby *result;
    Moby *moby;
    MobyForm *form;

    switch (link->type) {
    case 2:
        moby = link->moby;
        form = &moby->type->forms[moby->form];
        *mesh = form->mesh;
        *prims = form->prims;
        result = moby;
        break;
    case 3:
        result = link->moby;
        *mesh = result->type->mesh;
        *prims = 0;
        break;
    case 4:
        result = link->moby;
        *mesh = result->type->mesh;
        *prims = 0;
        break;
    default:
        *mesh = 0;
        *prims = 0;
        break;
    }
    return result;
}

static __inline__ Moby *SetTarget(FloorQuery *query, GridLink *link)
{
    return GetCollision(link, &query->mesh, &query->prims);
}

static __inline__ int CollectLinks(const VEC4 *lo, const VEC3 *hi, int a, int b)
{
    GridLink **cursor = g_dynaGridResults;
    WorldGrid *grid = G_dynaGrid;

    do {
        cursor += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(cursor, grid, lo, hi, a, b);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return cursor - g_dynaGridResults;
}

int MOBYCOLL_CollideDownRayWithWorldFloor__FPfP15CollSurfaceInfoPC4VEC3ffii(float *out, CollSurfaceInfo *surface, const VEC3 *pos, float depth, float radius, int a, int b)
{
    VEC4 low;
    FloorQuery query;
    GridLink **p;
    GridLink **end;
    GridLink *link;
    Moby *moby;
    int hit;
    int count;

    query.depth = depth;
    hit = 0;
    if (COL_CollideDownRayWithWorldMeshFloor__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3fPC13CollisionMesh(&query.depth, &surface->normal, surface->surface, pos, radius, G_pPrimaryCollisionMesh) != 0) {
        hit = 1;
        surface->type = hit;
    }
    SetBelow(&low, pos, query.depth);
    count = CollectLinks(&low, pos, a, b);
    p = g_dynaGridResults;
    end = p + count;
    for (; p != end; p++) {
        link = *p;
        moby = SetTarget(&query, link);
        if (query.mesh != 0) {
            if (COL_CollideDownRayWithMeshFloor__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4(&query.depth, &surface->normal, surface->surface, pos, radius, query.mesh, moby) != 0) {
                hit = 1;
                surface->type = link->type;
                surface->moby = link->moby;
            }
        } else if (query.prims != 0) {
            if (MOBYCOLL_CollideDownRayWithPrims__FPfP4VEC3PC4VEC3PC12MobyCollPrimiPC7MATRIX4(&query.depth, &surface->normal, pos, query.prims->prims, query.prims->count, moby) != 0) {
                hit = 1;
                surface->type = link->type;
                surface->moby = link->moby;
                surface->surface[0] = 0;
                surface->surface[1] = 0;
            }
        }
    }
    if (hit) {
        *out = query.depth;
    }
    return hit;
}
