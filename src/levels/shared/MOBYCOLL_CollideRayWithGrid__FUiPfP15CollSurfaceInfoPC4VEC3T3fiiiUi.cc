/* MOBYCOLL_CollideRayWithGrid__FUiPfP15CollSurfaceInfoPC4VEC3T3fiiiUi -- 756 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the first object of the grids that a ray meets, among those whose group is in the mask and, for a moby,
 * whose category is in the other mask. Returns whether something was hit; the distance is always written.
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
    MobyCollPrim *prims;            /* 0x04 */
} MobyCollPrimList;

/* The prims of a form: one list for normal collisions and one for bullets. */
typedef struct MobyForm {
    char pad_00[0xC];
    MobyCollPrimList *prims[2];     /* 0x0C */
    CollisionMesh *mesh;            /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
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
    CollisionMesh *mesh;            /* 0x08 */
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
    VEC3 point;                     /* 0x00 */
    PackedSurfaceInfo surface;      /* 0x0C */
    void *owner;                    /* 0x10 */
    int kind;                       /* 0x14 */
} CollSurfaceInfo;

extern "C" {
extern WorldGrid G_dynaGrid[2];
extern const WorldGridIntersectResult **g_dynaGridResults;
extern int WORLDGRID_IntersectRay__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2fii(const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *start, const VEC3 *dir, float length, int include, int exclude);
extern int COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC7MATRIX4i(float *t, VEC3 *outPoint, PackedSurfaceInfo *outSurface, const VEC3 *start, const VEC3 *dir, float length, const CollisionMesh *mesh, const MATRIX4 *matrix, int flags);
extern int MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(float *t, VEC3 *outPoint, const VEC3 *start, const VEC3 *dir, float length, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
}

/* A search of the two grids that hold the moving objects. The results go to one shared list. */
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

/* Finds the collision shape of an entry, a mesh or a list of prims, and returns its matrix. An entry of
   another kind has no shape; the matrix is not set then. */
static inline const MATRIX4 *GetShape(const WorldGridIntersectResult *entry, const CollisionMesh **mesh,
                                      const MobyCollPrimList **prims)
{
    const MATRIX4 *matrix;

    switch (entry->kind) {
    case GRID_MOBY: {
        Moby *moby = (Moby *)entry->owner;
        const MobyForm *form = &moby->type->forms[moby->form];

        matrix = &moby->matrix;
        *mesh = form->mesh;
        *prims = form->prims[0];
        break;
    }
    case GRID_LARGE_STATIC: {
        LargeStatic *large = (LargeStatic *)entry->owner;

        matrix = &large->matrix;
        *mesh = large->type->mesh;
        *prims = 0;
        break;
    }
    case GRID_SMALL_STATIC: {
        SmallStatic *small = (SmallStatic *)entry->owner;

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

static inline int IsInCategories(const Moby *moby, unsigned int categories)
{
    return ((1 << moby->type->category) & categories) != 0;
}

extern "C" int MOBYCOLL_CollideRayWithGrid__FUiPfP15CollSurfaceInfoPC4VEC3T3fiiiUi(unsigned int categories, float *outT,
    CollSurfaceInfo *outInfo, const VEC3 *start, const VEC3 *dir, float length, int include, int exclude, int flags,
    unsigned int groups)
{
    DynaGridQuery query;
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    int count;
    int hit = 0;

    count = query.IntersectRay(start, dir, length, include, exclude);
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        const WorldGridIntersectResult *entry = *it;
        const CollisionMesh *mesh;
        const MobyCollPrimList *prims;
        const MATRIX4 *matrix;

        if (!IsInGroups(entry, groups))
            continue;
        if (entry->kind == GRID_MOBY && !IsInCategories((Moby *)entry->owner, categories))
            continue;
        matrix = GetShape(entry, &mesh, &prims);
        if (mesh != 0) {
            if (COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC7MATRIX4i(&length,
                    &outInfo->point, &outInfo->surface, start, dir, length, mesh, matrix, flags)) {
                hit = 1;
                outInfo->kind = entry->kind;
                outInfo->owner = entry->owner;
            }
        } else if (prims != 0) {
            if (MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(&length, &outInfo->point,
                    start, dir, length, prims->prims, prims->count, matrix)) {
                hit = 1;
                outInfo->kind = entry->kind;
                outInfo->owner = entry->owner;
                outInfo->surface.type = 0;
                outInfo->surface.flags = 0;
            }
        }
    }
    *outT = length;
    return hit;
}
