/* Lvl08SpikeWall_Term__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the spike wall's two actor troupes and takes the wall out of the world
 * grid.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyType MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

/* A resting object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short handle;          /* 0x00, 0xFFFF when not entered */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct ACTOR_Troupe {
    char pad_00[0x1C];
    Moby *owner;                    /* 0x1C */
    const void *unk_20;             /* 0x20 */
    int step;                       /* 0x24 */
} ACTOR_Troupe;

typedef struct SpikeWallState {
    WorldGridIntersectResult link;      /* 0x00 */
    ACTOR_Troupe wall;              /* 0x08 */
    ACTOR_Troupe spikes;            /* 0x30 */
} SpikeWallState;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern void ACTOR_DestroyTroupe__FP12ACTOR_Troupe(ACTOR_Troupe *troupe);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int handle);

static __inline__ void RemoveEntry(WorldGrid *grid, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *handle);
        *handle = 0xFFFF;
    }
}

void Lvl08SpikeWall_Term__FP4Moby(Moby *self)
{
    SpikeWallState *state = self->state;

    ACTOR_DestroyTroupe__FP12ACTOR_Troupe(&state->wall);
    ACTOR_DestroyTroupe__FP12ACTOR_Troupe(&state->spikes);
    RemoveEntry(&G_dynaGrid[state->link.grid], &state->link.handle);
}
