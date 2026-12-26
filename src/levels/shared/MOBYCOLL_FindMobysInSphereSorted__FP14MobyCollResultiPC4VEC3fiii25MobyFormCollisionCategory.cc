/* MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the mobys whose position lies in a sphere and whose category is in the mask, up to the given number,
 * then sorts them by their distance. Returns how many were found. The kind of collision, the last argument, is
 * not used.
 *
 * The search of the grids is a member of a small object without data. The retail frame has four bytes for it
 * that no instruction uses; without the object the values behind it have other places in the frame.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
} Moby;

/* An object that a search of the grids has found. */
typedef struct WorldGridIntersectResult {
    char pad_00[4];
    Moby *owner;                    /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct MobyCollResult {
    Moby *moby;                     /* 0x00 */
    float distanceSquared;          /* 0x04 */
} MobyCollResult;

extern "C" {
extern WorldGrid G_dynaGrid[2];
extern const WorldGridIntersectResult **g_dynaGridResults;
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *min, const VEC3 *max, int include,
    int exclude);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));

/* Compares two results by their distance. */
extern int func_L01_029CE8(const void *first, const void *second);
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

static inline float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

extern "C" int MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(MobyCollResult *results,
    int max, const VEC3 *center, float radius, int include, int exclude, int categories, int category)
{
    int found = 0;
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
        float distanceSquared;

        if (IsFilteredOut(moby, categories))
            continue;
        distanceSquared = DistanceSquared(&moby->pos, center);
        if (distanceSquared < radius * radius) {
            results[found].moby = moby;
            results[found].distanceSquared = distanceSquared;
            found++;
            if (found == max)
                break;
        }
    }
    qsort(results, found, sizeof(MobyCollResult), func_L01_029CE8);
    return found;
}
