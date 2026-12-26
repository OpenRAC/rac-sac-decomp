/* MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first moby that a sphere touches, or 0. The category of the moby must be in the mask, and a moby
 * that belongs to a group must be in one of the given groups. The shape tested is the list of primitives of the
 * given kind, or the mesh when the moby has no such list.
 *
 * The search of the grids is a member of a small object without data. The retail frame has four bytes for it
 * that no instruction uses; without the object the values behind it have other places in the frame.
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

/* An object that a search of the grids has found. */
typedef struct WorldGridIntersectResult {
    char pad_00[4];
    Moby *owner;                    /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern "C" {
extern WorldGrid G_dynaGrid[2];
extern const WorldGridIntersectResult **g_dynaGridResults;
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *min, const VEC3 *max, int include,
    int exclude);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(const VEC3 *center, float radius,
    const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(const VEC3 *center, float radius, const CollisionMesh *mesh,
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

static inline int IsFilteredOut(const Moby *moby, int categories)
{
    return ((categories >> moby->type->category) ^ 1) & 1;
}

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

extern "C" Moby *MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(const VEC3 *center,
    float radius, int include, int exclude, int categories, int category, unsigned int groups)
{
    VEC3 lower;
    VEC3 upper;
    DynaGridQuery query;
    const WorldGridIntersectResult **it;
    const WorldGridIntersectResult **end;
    int count;

    SphereBounds(&lower, &upper, center, radius);
    count = query.IntersectBox(&lower, &upper, include, exclude);
    it = g_dynaGridResults;
    end = it + count;
    for (; it != end; it++) {
        Moby *moby = (*it)->owner;
        const MobyForm *form;
        const MobyCollPrimList *prims;
        int hit;

        if (IsFilteredOut(moby, categories))
            continue;
        if (moby->group != 0 && !(groups & (1 << moby->group)))
            continue;
        form = &moby->type->forms[moby->form];
        prims = form->prims[category];
        if (prims != 0) {
            hit = MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(center, radius,
                prims->prims, prims->count, &moby->matrix);
        } else {
            hit = COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(center, radius,
                form->mesh, &moby->matrix);
        }
        if (hit) {
            return moby;
        }
    }
    return 0;
}
