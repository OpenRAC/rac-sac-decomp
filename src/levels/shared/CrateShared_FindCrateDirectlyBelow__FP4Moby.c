/* CrateShared_FindCrateDirectlyBelow__FP4Moby -- 588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches the dynamic grids for an active crate that stands exactly one unit
 * below the given one and returns it, or 0.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    char pad_00[0x30];
    unsigned int id;        /* 0x30 */
} MobyType;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[4];
    MobyType *type;         /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;     /* 0x64 */
} Moby;

typedef struct {
    int unk_00;
    Moby *moby;             /* 0x04 */
} WorldGridIntersectResult;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern const VEC3 G_UpVector;
extern WorldGrid G_dynaGrid[2];
extern WorldGridIntersectResult **g_dynaGridResults;
extern unsigned int D_L01_002AE900[5];

extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(WorldGridIntersectResult **results, WorldGrid *grid, const VEC3 *min, const VEC3 *max, int mask, int attributes);

/* The corners of a grid query. */
typedef struct {
    VEC4 min;
    VEC4 max;               /* the callers pass the position itself instead */
} Box;

/* A byte-sized truth value, like the C++ bool. */
typedef struct {
    unsigned char value;
} Bool8;

static __inline__ unsigned char NearlyEqual(float a, float b, float eps)
{
    if (!(__builtin_fabsf(a - b) <= eps)) {
        return 0;
    }
    return 1;
}

/* Whether two vectors differ by at most eps on every axis. */
#define SAME_VEC(a, b, eps) ({ \
    const VEC3 *other = &(b); \
    float limit = (eps); \
    Bool8 same; \
    same.value = 0; \
    if (NearlyEqual((a).x, other->x, limit) && NearlyEqual((a).y, other->y, limit) \
        && NearlyEqual((a).z, other->z, limit)) { \
        same.value = 1; \
    } \
    same.value; \
})

static __inline__ WorldGridIntersectResult **Gather(const VEC3 *min, const VEC3 *max, int mask, int attributes)
{
    WorldGridIntersectResult **cur = g_dynaGridResults;
    WorldGrid *grid = G_dynaGrid;

    do {
        cur += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(cur, grid, min, max, mask, attributes);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return cur;
}

static __inline__ void Sub(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Set(VEC4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ WorldGridIntersectResult **GatherBelow(const VEC3 *pos, float depth, int mask, int attributes)
{
    Box box;

    Set(&box.min, pos->x, pos->y - depth, pos->z);
    return Gather((VEC3 *)&box.min, pos, mask, attributes);
}

Moby *CrateShared_FindCrateDirectlyBelow__FP4Moby(Moby *self)
{
    VEC4 below;
    WorldGridIntersectResult **cur;
    WorldGridIntersectResult **end;
    WorldGridIntersectResult **list;
    int count;
    Moby *moby;
    MobyType *type;
    unsigned int i;

    Sub(&below, &self->pos, &G_UpVector);
    end = GatherBelow(&self->pos, 1.01f, 0x29, 1);
    list = g_dynaGridResults;
    count = end - list;
    cur = list;
    end = cur + count;
    for (; cur != end; cur++) {
        moby = (*cur)->moby;
        type = moby->type;
        for (i = 0; i < 5; i++) {
            if (type != 0 && type->id == D_L01_002AE900[i]) {
                if ((moby->flags & 7) == 1 && moby->pos.y < self->pos.y
                    && SAME_VEC(below, moby->pos, 0.01f)) {
                    return moby;
                }
                break;
            }
        }
    }
    return 0;
}
