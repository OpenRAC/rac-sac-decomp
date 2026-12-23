/* AmoeboidTubes_Term__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the moby the tubes own and takes the tubes out of the dynamic grid.
 */

struct Moby;

/* The place of an object in the bounded entries of a grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00, 0xFFFF when it is in no grid */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    struct Moby *owner;             /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct AmoeboidTubesState {
    WorldGridIntersectResult entry; /* 0x00 */
    struct Moby *child;             /* 0x08 */
} AmoeboidTubesState;

typedef struct Moby {
    char pad_00[0x58];
    AmoeboidTubesState *state;      /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);

static __inline__ void RemoveEntry(WorldGrid *grid, WorldGridIntersectResult *entry)
{
    if (entry->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, entry->index);
        entry->index = 0xFFFF;
    }
}

void AmoeboidTubes_Term__FP4Moby(Moby *self)
{
    AmoeboidTubesState *state = self->state;

    MOBY_DestroyMoby__FP4MobybN21(state->child, 1, 1, 1);
    RemoveEntry(&G_dynaGrid[state->entry.grid], &state->entry);
}
