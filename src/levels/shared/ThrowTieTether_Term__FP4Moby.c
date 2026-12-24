/* ThrowTieTether_Term__FP4Moby -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the lines of a tether, takes it out of the collision grid and, except in level 4,
 * keeps it from coming back after a checkpoint.
 */

typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    struct Moby *moby;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct TetherState {
    WorldGridIntersectResult link;  /* 0x000 */
    Line_Group lines[3][2];         /* 0x008 */
    char pad_248[0x30];
    unsigned char active[3];        /* 0x278 */
    char pad_27B[0x29];
    unsigned char strandCount;      /* 0x2A4 */
} TetherState;

typedef struct Moby {
    char pad_00[0x58];
    TetherState *state;             /* 0x58 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int G_levelId;

extern void Line_Stop__FP10Line_Group(Line_Group *lines);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

static __inline__ void RemoveFromGrid(WorldGrid *grid, WorldGridIntersectResult *link)
{
    if (link->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->index);
        link->index = 0xFFFF;
    }
}

void ThrowTieTether_Term__FP4Moby(Moby *self)
{
    TetherState *state = self->state;
    unsigned int i;

    for (i = 0; i < state->strandCount; i++) {
        if (state->active[i]) {
            Line_Stop__FP10Line_Group(&state->lines[i][0]);
            Line_Stop__FP10Line_Group(&state->lines[i][1]);
        }
    }
    RemoveFromGrid(&G_dynaGrid[state->link.grid], &state->link);
    if (G_levelId != 4) {
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    }
}
