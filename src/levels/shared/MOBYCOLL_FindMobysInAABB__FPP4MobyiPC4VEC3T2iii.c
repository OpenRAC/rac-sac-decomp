/* MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lists up to maxMobys mobys whose grid cells touch the box given by its centre
 * and half extents and whose class category is enabled in the mask.
 * Returns how many were found.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
} Moby;

typedef struct WorldGridIntersectResult {
    int unk_00;                     /* 0x00 */
    Moby *moby;                     /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[2];
extern const WorldGridIntersectResult **g_dynaGridResults;

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
    const WorldGridIntersectResult **results, const WorldGrid *grid, const VEC3 *min,
    const VEC3 *max, int include, int exclude);

typedef struct Box {
    float min[4];                   /* 0x00 */
    float max[4];                   /* 0x10 */
    char pad_20[0x10];
} Box;

static __inline__ const WorldGridIntersectResult **Gather(const float *min, const float *max,
                                                          int include, int exclude)
{
    const WorldGridIntersectResult **cur = g_dynaGridResults;
    const WorldGrid *grid = G_dynaGrid;

    do {
        cur += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(
            cur, grid, (const VEC3 *)min, (const VEC3 *)max, include, exclude);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return cur;
}

static __inline__ int IsFilteredOut(const Moby *moby, int mask)
{
    return (mask & (1 << moby->type->category)) == 0;
}

int MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(Moby **mobys, int maxMobys,
                                                    const VEC3 *center, const VEC3 *extent,
                                                    int include, int exclude, int mask)
{
    Box box;
    const WorldGridIntersectResult **cur;
    const WorldGridIntersectResult **list;
    const WorldGridIntersectResult **result;
    const WorldGridIntersectResult **end;
    int count;
    int found = 0;

    box.min[0] = center->x - extent->x;
    box.min[1] = center->y - extent->y;
    box.min[2] = center->z - extent->z;
    box.max[0] = center->x + extent->x;
    box.max[1] = center->y + extent->y;
    box.max[2] = center->z + extent->z;
    cur = Gather(box.min, box.max, include, exclude);
    list = g_dynaGridResults;
    count = cur - list;
    result = list;
    end = list + count;
    for (; result != end; result++) {
        Moby *moby = (*result)->moby;

        if (!IsFilteredOut(moby, mask)) {
            mobys[found++] = moby;
            if (found == maxMobys)
                break;
        }
    }
    return found;
}
