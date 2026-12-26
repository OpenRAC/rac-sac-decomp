/* MOBYCOLL_CollideRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiP4Moby -- 648 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds what a ray meets: the level mesh, or an object of the grids other than one given moby. Every object is
 * tested over the whole length of the ray, and a mesh of an object is tested without the matrix of the object.
 * Returns whether something was hit, and stores the distance only then.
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
} Moby;

typedef struct StaticType {
    char pad_00[8];
    const CollisionMesh *mesh;      /* 0x08 */
} StaticType;

/* The two kinds of fixed scenery that the grids hold. */
typedef struct LargeStatic {
    MATRIX4 matrix;                 /* 0x00 */
    StaticType *type;               /* 0x40 */
} LargeStatic;

typedef struct SmallStatic {
    MATRIX4 matrix;                 /* 0x00 */
    StaticType *type;               /* 0x40 */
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
extern const CollisionMesh *G_pPrimaryCollisionMesh;
extern int WORLDGRID_IntersectRay__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2fii(
    const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *start, const VEC3 *dir, float length,
    int include, int exclude);
extern int COL_CollideRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshi(float *distance,
    VEC3 *outNormal, PackedSurfaceInfo *outSurface, const VEC3 *start, const VEC3 *dir, float length,
    const CollisionMesh *mesh, int flags);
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

/* Finds the collision shape of an entry, a mesh or a list of primitives, and returns its matrix. The two kinds of
   scenery are tested apart, as in the retail code, although both take the same fields. An entry of an unknown kind
   has no shape; its matrix is never set, and nothing uses it then. */
static inline const MATRIX4 *GetShape(const WorldGridIntersectResult *entry, const CollisionMesh **mesh,
                                      const MobyCollPrimList **prims)
{
    const MATRIX4 *matrix;

    switch (entry->kind) {
    case GRID_MOBY: {
        const Moby *moby = (const Moby *)entry->owner;
        const MobyForm *form = &moby->type->forms[moby->form];

        matrix = &moby->matrix;
        *mesh = form->mesh;
        *prims = form->prims[0];
        break;
    }
    case GRID_LARGE_STATIC: {
        const LargeStatic *large = (const LargeStatic *)entry->owner;

        matrix = &large->matrix;
        *mesh = large->type->mesh;
        *prims = 0;
        break;
    }
    case GRID_SMALL_STATIC: {
        const SmallStatic *small = (const SmallStatic *)entry->owner;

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

extern "C" int MOBYCOLL_CollideRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiP4Moby(float *outDistance,
    CollSurfaceInfo *outInfo, const VEC3 *start, const VEC3 *dir, float length, int include, int exclude,
    const Moby *ignore)
{
    DynaGridQuery query;
    float distance = length;
    const CollisionMesh *mesh;
    const MobyCollPrimList *prims;
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    int count;
    int hit = 0;

    if (COL_CollideRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshi(&distance,
            &outInfo->normal, &outInfo->surface, start, dir, length, G_pPrimaryCollisionMesh, 0)) {
        hit = 1;
        outInfo->kind = 1;
    }
    count = query.IntersectRay(start, dir, length, include, exclude);
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        const WorldGridIntersectResult *entry = *it;
        const MATRIX4 *matrix;

        if (entry->kind == GRID_MOBY && entry->owner == ignore)
            continue;
        matrix = GetShape(entry, &mesh, &prims);
        if (mesh != 0) {
            if (COL_CollideRayWithWorldMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshi(&distance,
                    &outInfo->normal, &outInfo->surface, start, dir, length, mesh, 0)) {
                hit = 1;
                outInfo->kind = entry->kind;
                outInfo->owner = entry->owner;
            }
        } else if (prims != 0) {
            if (MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(&distance,
                    &outInfo->normal, start, dir, length, prims->prims, prims->count, matrix)) {
                hit = 1;
                outInfo->kind = entry->kind;
                outInfo->owner = entry->owner;
                outInfo->surface.type = 0;
                outInfo->surface.flags = 0;
            }
        }
    }
    if (hit)
        *outDistance = distance;
    return hit;
}
