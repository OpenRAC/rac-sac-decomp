/* MOBYCOLL_ContactSphereWithWorld__FP16COL_ContactPointPC7MATRIX3PC4VEC3fiii -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the contacts of a sphere with the level mesh and with the objects of the grids, one for each
 * direction of the given axes.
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

typedef struct MATRIX3 MATRIX3;
typedef struct COL_ContactPoint COL_ContactPoint;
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

extern "C" {
extern WorldGrid G_dynaGrid[2];
extern const WorldGridIntersectResult **g_dynaGridResults;
extern const CollisionMesh *G_pPrimaryCollisionMesh;
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *min, const VEC3 *max, int include,
    int exclude);
extern void COL_ContactSphereWithWorldMesh__FP16COL_ContactPointPC7MATRIX3PC4VEC3fPC13CollisionMeshi(COL_ContactPoint *contacts,
    const MATRIX3 *axes, const VEC3 *center, float radius, const CollisionMesh *mesh, int flags);
extern void COL_ContactSphereWithMesh__FP16COL_ContactPointPC7MATRIX3PC4VEC3fPC13CollisionMeshPC7MATRIX4i(
    COL_ContactPoint *contacts, const MATRIX3 *axes, const VEC3 *center, float radius, const CollisionMesh *mesh,
    const MATRIX4 *matrix, int flags);
extern void MOBYCOLL_ContactSphereWithPrims__FP16COL_ContactPointPC7MATRIX3PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    COL_ContactPoint *contacts, const MATRIX3 *axes, const VEC3 *center, float radius, const MobyCollPrim *prims, int count,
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

extern "C" void MOBYCOLL_ContactSphereWithWorld__FP16COL_ContactPointPC7MATRIX3PC4VEC3fiii(COL_ContactPoint *contacts,
    const MATRIX3 *axes, const VEC3 *center, float radius, int include, int exclude, int flags)
{
    VEC3 lower;
    VEC3 upper;
    DynaGridQuery query;
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    int count;

    COL_ContactSphereWithWorldMesh__FP16COL_ContactPointPC7MATRIX3PC4VEC3fPC13CollisionMeshi(contacts, axes, center,
        radius, G_pPrimaryCollisionMesh, flags);
    SphereBounds(&lower, &upper, center, radius);
    count = query.IntersectBox(&lower, &upper, include, exclude);
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        const WorldGridIntersectResult *entry = *it;
        const CollisionMesh *mesh;
        const MobyCollPrimList *prims;
        const MATRIX4 *matrix = GetShape(entry, &mesh, &prims);

        if (mesh != 0) {
            COL_ContactSphereWithMesh__FP16COL_ContactPointPC7MATRIX3PC4VEC3fPC13CollisionMeshPC7MATRIX4i(contacts,
                axes, center, radius, mesh, matrix, flags);
        } else if (prims != 0) {
            MOBYCOLL_ContactSphereWithPrims__FP16COL_ContactPointPC7MATRIX3PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
                contacts, axes, center, radius, prims->prims, prims->count, matrix);
        }
    }
}
