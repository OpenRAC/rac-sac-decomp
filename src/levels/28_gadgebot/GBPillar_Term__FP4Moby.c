/* GBPillar_Term__FP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the pillar out of the dynamic world grid and stops its sound.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

typedef struct PillarParams {
    struct Moby *widget;                    /* 0x00 */
    struct Moby *wheel;                     /* 0x04 */
    struct Moby *attached;                  /* 0x08 */
    float height;                           /* 0x0C */
    char pad_10[4];
    unsigned char falls;                    /* 0x14 */
    unsigned char locksAtTop;               /* 0x15 */
    unsigned char staysActive;              /* 0x16 */
} PillarParams;

typedef struct GridEntry {
    unsigned short index;                   /* 0x00, 0xFFFF when it is in no grid */
    unsigned char unk_02;
    unsigned char grid;                     /* 0x03 */
    const struct Moby *moby;                /* 0x04 */
} GridEntry;

typedef struct PillarState {
    int atTop;                              /* 0x00 */
    GridEntry entry;                        /* 0x04 */
    float speed;                            /* 0x0C */
    unsigned int sound;                     /* 0x10 */
    unsigned char activated;                /* 0x14 */
} PillarState;

typedef struct MATRIX4 {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x14];
    PillarParams *params;                   /* 0x54 */
    PillarState *state;                     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct WorldGrid {
    char data[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

static __inline__ void RemoveFromGrid(WorldGrid *grid, GridEntry *entry)
{
    if (entry->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, entry->index);
        entry->index = 0xFFFF;
    }
}

void GBPillar_Term__FP4Moby(Moby *self)
{
    PillarState *state = self->state;

    RemoveFromGrid(&G_dynaGrid[state->entry.grid], &state->entry);
    if (state->sound != G_invalidSoundHandle) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
    }
}
