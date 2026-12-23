/* Lvl10Door_Moved__FP4Moby -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the entry of a door in the dynamic world grid: large boxes go to the
 * coarse grid, and a door without a box is taken out.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Lvl07Platform_Moved__FP4Moby.c.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct MobySeq {
    char pad_00[0xC];
    int solid;                              /* 0x0C */
    int f10;                                /* 0x10 */
    int f14;                                /* 0x14 */
    char pad_18[0x1C];
} MobySeq;

typedef struct MobyClass {
    char pad_00[4];
    MobySeq *seqs;                          /* 0x04 */
    char pad_08[0x43];
    u8 mode;                                /* 0x4B */
} MobyClass;

struct Moby;

/* The place of an object in the bounded entries of a grid. */
typedef struct GridEntry {
    u16 index;                              /* 0x00, 0xFFFF when it is in no grid */
    u8 f02;
    u8 grid;                                /* 0x03 */
    const struct Moby *moby;                /* 0x04 */
} GridEntry;

typedef struct DoorData {
    GridEntry entry;
} DoorData;

typedef struct Moby {
    char pad_00[0x40];
    MobyClass *cls;                         /* 0x40 */
    u8 seq;                                 /* 0x44 */
    char pad_45[0x13];
    DoorData *data;                         /* 0x58 */
    char pad_5C[8];
    u32 flags;                              /* 0x64 */
} Moby;

typedef struct WorldGrid {
    char data[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[2];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *min, Vec4 *max, const Moby *moby);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridEntry *entry, const Vec4 *min, const Vec4 *max, u32 flags);

static __inline__ void RemoveFromGrid(WorldGrid *grid, GridEntry *entry)
{
    if (entry->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, entry->index);
        entry->index = 0xFFFF;
    }
}

static __inline__ void RemoveEntry(GridEntry *entry)
{
    RemoveFromGrid(&G_dynaGrid[entry->grid], entry);
}

static __inline__ void AddEntry(GridEntry *entry, const Vec4 *min, const Vec4 *max, u32 flags, int grid)
{
    RemoveEntry(entry);
    entry->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], entry, min, max, flags);
}

static __inline__ int IsLarge(const Vec4 *min, const Vec4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

void Lvl10Door_Moved__FP4Moby(Moby *moby)
{
    const MobySeq *seq = &moby->cls->seqs[moby->seq];
    GridEntry *entry = &moby->data->entry;
    u32 base = moby->flags & 0x1420;
    u32 open = base | 1;
    u32 flags = base | 0x81;
    u32 attributes;
    Vec4 min;
    Vec4 max;

    if (seq->solid == 0) {
        flags = open;
    }
    if (seq->f10 != 0) {
        flags |= 0x100;
    }
    if (seq->f14 != 0) {
        flags |= 0x200;
    }
    if (moby->cls->mode == 1) {
        flags |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        flags |= 0x400;
    }
    attributes = flags | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, entry->moby)) {
        AddEntry(entry, &min, &max, attributes, IsLarge(&min, &max));
    } else {
        RemoveEntry(entry);
    }
}
