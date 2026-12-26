/* MOBYCOLL_FindMobysWithSphereArray__FPP4MobyiPC6Sphereiiii25MobyFormCollisionCategory -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the mobys that at least one sphere of an array touches and whose category is in the mask, up to the
 * given number. The shape tested is the list of primitives of the given kind, or the mesh when the moby has no
 * such list. Returns how many were found.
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

typedef struct Sphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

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
extern int MOBYCOLL_TestSpheresWithPrims__FPC6SphereiPC12MobyCollPrimiPC7MATRIX4(const Sphere *spheres, int numSpheres,
    const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern int COL_TestSpheresWithMesh__FPC6SphereiPC13CollisionMeshPC7MATRIX4(const Sphere *spheres, int numSpheres, const CollisionMesh *mesh,
    const MATRIX4 *matrix);
extern void MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32(VEC3 *outMin, VEC3 *outMax, const VEC3 *minA, const VEC3 *maxA,
    const VEC3 *minB, const VEC3 *maxB);
}

/* A search of the two grids. The results go to one shared list, so the object itself holds no data; the functions
   that search the grids keep room for it in their stack frame. */
class DynaGridQuery {
public:
    ~DynaGridQuery() {}

    int IntersectBox(const VEC3 *min, const VEC3 *max, int include, int exclude)
    {
        const WorldGridIntersectResult **out = g_dynaGridResults;

        for (unsigned int i = 0; i < 2; i++) {
            out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
                out, &G_dynaGrid[i], min, max, include, exclude);
        }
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

/* Makes a box larger so that it also holds a sphere. */
static inline void AddSphere(VEC3 *min, VEC3 *max, const VEC3 *center, float radius)
{
    VEC3 sphereMin;
    VEC3 sphereMax;

    SphereBounds(&sphereMin, &sphereMax, center, radius);
    MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32(min, max, min, max, &sphereMin, &sphereMax);
}

extern "C" int MOBYCOLL_FindMobysWithSphereArray__FPP4MobyiPC6Sphereiiii25MobyFormCollisionCategory(Moby **mobys, int max,
    const Sphere *spheres, int numSpheres, int include, int exclude, int categories, int category)
{
    VEC3 lower;
    VEC3 upper;

    SphereBounds(&lower, &upper, &spheres[0].center, spheres[0].radius);
    for (int i = 1; i < numSpheres; i++) {
        AddSphere(&lower, &upper, &spheres[i].center, spheres[i].radius);
    }

    int found = 0;
    DynaGridQuery query;
    int count = query.IntersectBox(&lower, &upper, include, exclude);
    const WorldGridIntersectResult **it = g_dynaGridResults;
    const WorldGridIntersectResult **end = it + count;

    for (; it != end; it++) {
        Moby *moby = (*it)->owner;
        const MobyForm *form;
        const MobyCollPrimList *prims;
        int hit;

        if (IsFilteredOut(moby, categories))
            continue;
        form = &moby->type->forms[moby->form];
        prims = form->prims[category];
        if (prims != 0) {
            hit = MOBYCOLL_TestSpheresWithPrims__FPC6SphereiPC12MobyCollPrimiPC7MATRIX4(spheres, numSpheres,
                prims->prims, prims->count, &moby->matrix);
        } else {
            hit = COL_TestSpheresWithMesh__FPC6SphereiPC13CollisionMeshPC7MATRIX4(spheres, numSpheres,
                form->mesh, &moby->matrix);
        }
        if (hit) {
            mobys[found++] = moby;
            if (found == max)
                break;
        }
    }
    return found;
}
