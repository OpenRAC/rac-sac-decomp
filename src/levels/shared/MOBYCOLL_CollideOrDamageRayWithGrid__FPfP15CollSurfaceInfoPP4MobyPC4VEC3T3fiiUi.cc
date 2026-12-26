/* MOBYCOLL_CollideOrDamageRayWithGrid__FPfP15CollSurfaceInfoPP4MobyPC4VEC3T3fiiUi -- 768 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the nearest object of the grids that a shot along a ray meets and whose group is in the mask: every hit
 * shortens the ray for the next object. A moby that has primitives for bullets is tested with those, any other
 * object with its mesh or its primitives. Always stores where the ray stops and the moby that was hit, or 0,
 * and returns whether something was hit.
 *
 * The search of the grids is a member of a small object without data. The retail frame has four bytes for it
 * that no instruction uses; without the object the values behind it have other places in the frame.
 *
 * GetShape is adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_020570.c.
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
    const MobyCollPrim *prims;      /* 0x04 */
} MobyCollPrimList;

/* One of the forms of a moby: the primitives for normal collisions, those for bullets, and the mesh. */
typedef struct MobyForm {
    char pad_00[0xC];
    const MobyCollPrimList *prims[2]; /* 0x0C */
    const CollisionMesh *mesh;      /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x36];
    unsigned char group;            /* 0x7B */
} Moby;

typedef struct StaticType {
    char pad_00[8];
    const CollisionMesh *mesh;      /* 0x08 */
} StaticType;

/* The two kinds of fixed scenery that the grids hold. */
typedef struct LargeStatic {
    MATRIX4 matrix;                 /* 0x00 */
    StaticType *type;               /* 0x40 */
    char pad_44[0x1C];
    unsigned char group;            /* 0x60 */
} LargeStatic;

typedef struct SmallStatic {
    MATRIX4 matrix;                 /* 0x00 */
    StaticType *type;               /* 0x40 */
    char pad_44[0xE];
    unsigned char group;            /* 0x52 */
} SmallStatic;

enum {
    GRID_MOBY = 2,
    GRID_LARGE_STATIC = 3,
    GRID_SMALL_STATIC = 4
};

/* An object that a search of the grids has found. */
typedef struct WorldGridIntersectResult {
    char pad_00[2];
    unsigned char kind;             /* 0x02 */
    char pad_03;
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

extern "C" {
extern WorldGrid G_dynaGrid[2];
extern const WorldGridIntersectResult **g_dynaGridResults;
extern int WORLDGRID_IntersectRay__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2fii(
    const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *start, const VEC3 *dir, float length,
    int include, int exclude);
extern int COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC7MATRIX4i(
    float *distance, VEC3 *outNormal, PackedSurfaceInfo *outSurface, const VEC3 *start, const VEC3 *dir, float length,
    const CollisionMesh *mesh, const MATRIX4 *matrix, int flags);
extern int MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(float *distance, VEC3 *outNormal,
    const VEC3 *start, const VEC3 *dir, float length, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
}

/* A search of the two grids. The results go to one shared list, so the object itself holds no data; the functions
   that search the grids keep room for it in their stack frame. */
class DynaGridQuery {
public:
    ~DynaGridQuery() {}

    int IntersectRay(const VEC3 *start, const VEC3 *dir, float length, int include, int exclude)
    {
        const WorldGridIntersectResult **out = g_dynaGridResults;
        const WorldGrid *grid = G_dynaGrid;

        do {
            out += WORLDGRID_IntersectRay__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2fii(
                out, grid, start, dir, length, include, exclude);
            grid++;
        } while (grid < G_dynaGrid + 2);
        return out - g_dynaGridResults;
    }
};

/* An empty mask, or a moby without a group, lets the object through. */
static inline unsigned char IsInGroups(const WorldGridIntersectResult *entry, unsigned int groups)
{
    unsigned int group;
    unsigned int bit;

    if (groups == 0)
        return 1;
    switch (entry->kind) {
    case GRID_MOBY:
        group = ((Moby *)entry->owner)->group;
        if (group == 0)
            return 1;
        break;
    case GRID_LARGE_STATIC:
        group = ((LargeStatic *)entry->owner)->group;
        break;
    case GRID_SMALL_STATIC:
        group = ((SmallStatic *)entry->owner)->group;
        break;
    default:
        return 0;
    }
    bit = 1 << group;
    return (groups & bit) != 0;
}

/* Finds what an entry collides with, a mesh or a list of primitives, and its matrix, and gives the moby when the
   entry is one. The primitives for bullets go before the mesh. Returns whether there is a shape. The two kinds of
   scenery are tested apart, as in the retail code, although both take the same fields. */
static inline unsigned char GetShape(const WorldGridIntersectResult *entry, Moby **outMoby, const MATRIX4 **matrix,
                                     const CollisionMesh **mesh, const MobyCollPrimList **prims)
{
    switch (entry->kind) {
    case GRID_MOBY: {
        Moby *moby = (Moby *)entry->owner;
        const MobyForm *form = &moby->type->forms[moby->form];

        *matrix = &moby->matrix;
        if (form->prims[1] != 0) {
            *prims = form->prims[1];
            *mesh = 0;
        } else {
            *mesh = form->mesh;
            *prims = form->prims[0];
        }
        *outMoby = moby;
        return 1;
    }
    case GRID_LARGE_STATIC: {
        const LargeStatic *large = (const LargeStatic *)entry->owner;

        *matrix = &large->matrix;
        *prims = 0;
        *mesh = large->type->mesh;
        *outMoby = 0;
        return 1;
    }
    case GRID_SMALL_STATIC: {
        const SmallStatic *small = (const SmallStatic *)entry->owner;

        *matrix = &small->matrix;
        *prims = 0;
        *mesh = small->type->mesh;
        *outMoby = 0;
        return 1;
    }
    }
    return 0;
}

extern "C" int MOBYCOLL_CollideOrDamageRayWithGrid__FPfP15CollSurfaceInfoPP4MobyPC4VEC3T3fiiUi(float *outDistance,
    CollSurfaceInfo *outInfo, Moby **outMoby, const VEC3 *start, const VEC3 *dir, float length, int include,
    int exclude, unsigned int groups)
{
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    DynaGridQuery query;
    float distance = length;
    int hit = 0;
    int count;

    *outMoby = 0;
    count = query.IntersectRay(start, dir, distance, include, exclude);
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        const WorldGridIntersectResult *entry = *it;
        Moby *moby;
        const MATRIX4 *matrix;
        const CollisionMesh *mesh;
        const MobyCollPrimList *prims;

        if (GetShape(entry, &moby, &matrix, &mesh, &prims) && IsInGroups(entry, groups)) {
            if (mesh != 0) {
                if (COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC7MATRIX4i(
                        &distance, &outInfo->normal, &outInfo->surface, start, dir, distance, mesh, matrix, 0)) {
                    hit = 1;
                    *outMoby = moby;
                    outInfo->kind = entry->kind;
                    outInfo->owner = entry->owner;
                }
            } else if (prims != 0) {
                if (MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(&distance,
                        &outInfo->normal, start, dir, distance, prims->prims, prims->count, matrix)) {
                    hit = 1;
                    *outMoby = moby;
                    outInfo->kind = entry->kind;
                    outInfo->owner = entry->owner;
                    outInfo->surface.type = 0;
                    outInfo->surface.flags = 0;
                }
            }
        }
    }
    *outDistance = distance;
    return hit;
}
