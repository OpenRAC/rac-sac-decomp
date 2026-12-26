/* func_L17_0E5F40 -- 608 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the mobys of one section that stand inside a cone.
 * The grid is asked for everything in the box around the cone; a moby is kept when it is in front
 * of the tip, between the shortest and the longest distance, and close enough to the axis. Each
 * entry holds the moby and its distance from the tip.
 * Returns the number of entries, max at most.
 * The retail frame holds one vector in the loop that no instruction uses; it is declared here as
 * `unread`.
 */

typedef struct VEC3 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} VEC3;

typedef struct MATRIX4 {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x3F];
    unsigned char section;          /* 0x7B */
} Moby;

typedef struct ConeConfig {
    float range;                    /* 0x00 */
    float field_04;
    float minRange;                 /* 0x08 */
    float slope;                    /* 0x0C */
    float minCosine;                /* 0x10 */
} ConeConfig;

typedef struct ConeTarget {
    Moby *moby;                     /* 0x0 */
    float distance;                 /* 0x4 */
} ConeTarget;

typedef struct GridEntry {
    int field_00;                   /* 0x0 */
    Moby *moby;                     /* 0x4 */
} GridEntry;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[2];
extern GridEntry **g_dynaGridResults;
extern void GetAABBFromCone__FP4VEC3T0PC4VEC3T2ff(VEC3 *lo, VEC3 *hi, const VEC3 *tip, const VEC3 *axis, float length, float radius);
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(GridEntry **out, const WorldGrid *grid, const VEC3 *lo, const VEC3 *hi, int typeFlags, int flag);
extern float sqrtf(float x);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ int QueryGrids(const VEC3 *lo, const VEC3 *hi, int typeFlags)
{
    GridEntry **out = g_dynaGridResults;
    const WorldGrid *grid = G_dynaGrid;

    do {
        out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(out, grid, lo, hi, typeFlags, 1);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return out - g_dynaGridResults;
}

int func_L17_0E5F40(ConeTarget *results, int max, const MATRIX4 *aim, const ConeConfig *config, int section)
{
    VEC3 lo;
    VEC3 hi;
    int found = 0;
    float range2 = config->range * config->range;
    float minRange2 = config->minRange * config->minRange;
    GridEntry **entry;
    GridEntry **end;
    int count;

    GetAABBFromCone__FP4VEC3T0PC4VEC3T2ff(&lo, &hi, &aim->pos, &aim->forward, config->range, config->slope * config->range);
    count = QueryGrids(&lo, &hi, 0x469);
    entry = g_dynaGridResults;
    end = entry + count;
    for (; entry != end; entry++) {
        Moby *moby = (*entry)->moby;
        VEC3 unread;
        VEC3 delta;
        float dot;
        float length2;
        float length;

        if (moby->section != section) {
            continue;
        }
        Sub(&delta, &moby->pos, &aim->pos);
        dot = Dot(&aim->forward, &delta);
        if (dot < 0.0f) {
            continue;
        }
        length2 = Dot(&delta, &delta);
        if (length2 > range2) {
            continue;
        }
        if (length2 < minRange2) {
            continue;
        }
        length = Sqrt(length2);
        if (dot < config->minCosine * length) {
            continue;
        }
        results[found].moby = moby;
        results[found].distance = length;
        found++;
        if (found >= max) {
            return found;
        }
    }
    return found;
}
