/* MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby -- 764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds what a bullet with the size of a sphere touches: the level mesh, or an object of the grids other than
 * one given moby. A moby is tested with its primitives for bullets, or with its normal shape when it has none.
 * Returns whether something was hit.
 *
 * The search of the grids is a member of a small object without data. The retail frame has four bytes for it
 * that no instruction uses; without the object the values behind it have other places in the frame. The tests
 * of the two lists of primitives are two branches with the same body, which the compiler joined. That there
 * were two shows in the registers that the retail code uses: with the test written once the choice is another
 * one.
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
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *min, const VEC3 *max, int include,
    int exclude);
extern int COL_IntersectSphereWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshi(float *outRadius,
    VEC3 *outPoint, VEC3 *outNormal, PackedSurfaceInfo *outSurface, const VEC3 *center, float radius,
    const CollisionMesh *mesh, int flags);
extern unsigned char COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(
    float *outRadius, VEC3 *outPoint, VEC3 *outNormal, PackedSurfaceInfo *outSurface, const VEC3 *center, float radius,
    const CollisionMesh *mesh, const MATRIX4 *matrix, int flags);
extern int MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(float *outRadius,
    VEC3 *outPoint, VEC3 *outNormal, const VEC3 *center, float radius, const MobyCollPrim *prims, int count,
    const MATRIX4 *matrix);
}

/* A search of the two grids. The results go to one shared list, so the object itself holds no data; the functions
   that search the grids keep room for it in their stack frame. */
class DynaGridQuery {
public:
    ~DynaGridQuery() {}

    int IntersectBox(const VEC3 *min, const VEC3 *max, int include, int exclude)
    {
        const WorldGridIntersectResult **out = g_dynaGridResults;
        const WorldGrid *grid = G_dynaGrid;

        do {
            out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
                out, grid, min, max, include, exclude);
            grid++;
        } while (grid < G_dynaGrid + 2);
        return out - g_dynaGridResults;
    }
};

/* The box around a sphere. */
static inline void SphereBounds(VEC3 *min, VEC3 *max, const VEC3 *center, float radius)
{
    min->x = center->x - radius;
    min->y = center->y - radius;
    min->z = center->z - radius;
    max->x = center->x + radius;
    max->y = center->y + radius;
    max->z = center->z + radius;
}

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

/* The primitives for bullets, when the entry is a moby. */
static inline const MobyCollPrimList *GetBulletPrims(const WorldGridIntersectResult *entry)
{
    if (entry->kind == GRID_MOBY) {
        const Moby *moby = (const Moby *)entry->owner;
        const MobyForm *form = &moby->type->forms[moby->form];

        return form->prims[1];
    }
    return 0;
}

extern "C" int MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(float *outRadius,
    VEC3 *outPoint, CollSurfaceInfo *outInfo, const VEC3 *center, float radius, int include, int exclude, Moby *ignore)
{
    VEC3 lower;
    VEC3 upper;
    DynaGridQuery query;
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    int count;
    int hit = 0;

    if (COL_IntersectSphereWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshi(outRadius,
            outPoint, &outInfo->normal, &outInfo->surface, center, radius, G_pPrimaryCollisionMesh, 0)) {
        hit = 1;
        outInfo->kind = 1;
    }
    SphereBounds(&lower, &upper, center, radius);
    count = query.IntersectBox(&lower, &upper, include, exclude);
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        const WorldGridIntersectResult *entry = *it;
        const CollisionMesh *mesh;
        const MobyCollPrimList *prims;
        const MobyCollPrimList *bulletPrims;
        const MATRIX4 *matrix;

        if (ignore != 0 && entry->kind == GRID_MOBY && entry->owner == ignore)
            continue;
        matrix = GetShape(entry, &mesh, &prims);
        bulletPrims = GetBulletPrims(entry);
        if (bulletPrims != 0) {
            if (MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(outRadius,
                    outPoint, &outInfo->normal, center, radius, bulletPrims->prims, bulletPrims->count, matrix)) {
                hit = 1;
                outInfo->kind = entry->kind;
                outInfo->owner = entry->owner;
                outInfo->surface.type = 0;
                outInfo->surface.flags = 0;
            }
        } else if (prims != 0) {
            if (MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(outRadius,
                    outPoint, &outInfo->normal, center, radius, prims->prims, prims->count, matrix)) {
                hit = 1;
                outInfo->kind = entry->kind;
                outInfo->owner = entry->owner;
                outInfo->surface.type = 0;
                outInfo->surface.flags = 0;
            }
        } else if (mesh != 0) {
            if (COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(
                    outRadius, outPoint, &outInfo->normal, &outInfo->surface, center, radius, mesh, matrix, 0)) {
                hit = 1;
                outInfo->kind = entry->kind;
                outInfo->owner = entry->owner;
            }
        }
    }
    return hit;
}
