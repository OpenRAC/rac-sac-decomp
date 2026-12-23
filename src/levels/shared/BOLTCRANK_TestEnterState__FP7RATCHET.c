/* BOLTCRANK_TestEnterState__FP7RATCHET -- 612 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for a bolt crank level with the player and in front of him, and
 * remembers it. Fails when a moby of category 1 is in front of him.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;        /* 0x30 */
    char pad_34[0x17];
    unsigned char category; /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x04];
    MobyType *type;         /* 0x40 */
    unsigned char form;     /* 0x44 */
    unsigned char mode;     /* 0x45 */
} Moby;

typedef struct RATCHET {
    char pad_000[0x20];
    VEC3 facing;            /* 0x20 */
    char pad_02C[0x04];
    VEC3 pos;               /* 0x30 */
    char pad_03C[0xB1C];
    Moby *boltcrankMoby;    /* 0xB58 */
} RATCHET;

typedef struct GridEntry {
    int unk_00;
    Moby *moby;             /* 0x04 */
} GridEntry;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct QueryBox {
    VEC3 min;               /* 0x00 */
    char pad_0C[0x04];
    VEC3 max;               /* 0x10 */
    char pad_1C[0x14];
} QueryBox;

extern VEC3 D_L03_002D8B28;
extern GridEntry **g_dynaGridResults;
extern WorldGrid G_dynaGrid[2];
extern int WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(GridEntry **results, WorldGrid *grid, const VEC3 *min, const VEC3 *max, int typeFlags, int flags);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ int QueryGrids(const VEC3 *min, const VEC3 *max)
{
    GridEntry **out = g_dynaGridResults;
    WorldGrid *grid = G_dynaGrid;

    do {
        out += WORLDGRID_IntersectBox__FPPC24WorldGridIntersectResultPC9WorldGridPC4VEC3T2ii(out, grid, min, max, 0x69, 1);
        grid++;
    } while (grid < G_dynaGrid + 2);
    return out - g_dynaGridResults;
}

static __inline__ int FindNearby(const VEC3 *pos)
{
    QueryBox box;

    Subtract(&box.min, pos, &D_L03_002D8B28);
    Add(&box.max, pos, &D_L03_002D8B28);
    return QueryGrids(&box.min, &box.max);
}

int BOLTCRANK_TestEnterState__FP7RATCHET(RATCHET *self)
{
    int count = FindNearby(&self->pos);
    GridEntry **entry = g_dynaGridResults;
    GridEntry **end = entry + count;
    Moby *crank = 0;

    for (; entry != end; entry++) {
        Moby *moby = (*entry)->moby;
        VEC3 delta;

        if (moby->type->category == 1) {
            Subtract(&delta, &moby->pos, &self->pos);
            if (Dot(&delta, &self->facing) > 0.0f) {
                return 0;
            }
        }
        if (moby->type->id == 0x8EFF9FA6 && moby->mode != 2) {
            Subtract(&delta, &moby->pos, &self->pos);
            if (Dot(&delta, &self->facing) > 0.0f && __builtin_fabsf(delta.y) < 0.25f) {
                crank = moby;
            }
        }
    }
    if (crank != 0) {
        self->boltcrankMoby = crank;
        return 1;
    }
    return 0;
}
