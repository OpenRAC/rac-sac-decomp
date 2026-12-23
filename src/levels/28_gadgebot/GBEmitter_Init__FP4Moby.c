/* GBEmitter_Init__FP4Moby -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the emitter to the dynamic world grid and clears its targets and
 * arcs; the range in the parameters is squared for the distance tests.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Lvl07Platform_Moved__FP4Moby.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;

/* The place of an object in the bounded entries of a grid. */
typedef struct GridEntry {
    unsigned short index;                   /* 0x00, 0xFFFF when it is in no grid */
    unsigned char unk_02;
    unsigned char grid;                     /* 0x03 */
    const struct Moby *moby;                /* 0x04 */
} GridEntry;

/* One electric arc from the pool. */
typedef struct Electric_Config {
    char pad_00[0x14];
    float fadeTime;                         /* 0x14 */
} Electric_Config;

typedef struct Electric_Data {
    char pad_00[0x20];
    const Electric_Config *config;          /* 0x20 */
    float time;                             /* 0x24 */
    char pad_28[8];
    signed char phase;                      /* 0x30 */
} Electric_Data;

typedef struct SoundHandle {
    int id;
} SoundHandle;

typedef struct EmitterState {
    GridEntry entry;                        /* 0x00 */
    VEC3 top;                               /* 0x08 */
    struct Moby *targets[3];                /* 0x14 */
    Electric_Data *arcs[3][3];              /* 0x20 */
    unsigned int targetCount;               /* 0x44 */
    void *energyTarget;                     /* 0x48 */
    SoundHandle sound;                              /* 0x4C */
} EmitterState;

typedef struct EmitterParams {
    float range;                            /* 0x00, squared by the init */
} EmitterParams;

typedef struct MobySeq {
    char pad_00[0xC];
    int solid;                              /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    char pad_18[0x1C];
} MobySeq;

typedef struct MobyType {
    char pad_00[4];
    MobySeq *seqs;                          /* 0x04 */
    char pad_08[0x43];
    unsigned char mode;                     /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;                           /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos;                               /* 0x30 */
    float unk_3C;
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0xF];
    EmitterParams *params;                  /* 0x54 */
    EmitterState *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;             /* 0x76 */
} Moby;

typedef struct WorldGrid {
    char data[0x68];
} WorldGrid;

typedef struct GridPoint {
    float x, y, z, w;
} GridPoint;

extern WorldGrid G_dynaGrid[2];
extern SoundHandle G_invalidSoundHandle;

extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(GridPoint *min, GridPoint *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridEntry *entry, const GridPoint *min, const GridPoint *max, unsigned int flags);

static __inline__ void InitEntry(GridEntry *entry, const Moby *moby)
{
    entry->unk_02 = 2;
    entry->index = 0xFFFF;
    entry->moby = moby;
}

static __inline__ void AddEntry(GridEntry *entry, const GridPoint *min, const GridPoint *max, unsigned int flags, int grid)
{
    entry->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], entry, min, max, flags);
}

static __inline__ int IsLarge(const GridPoint *min, const GridPoint *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void MoveAlong(VEC3 *out, const VEC3 *from, const VEC3 *dir, float distance)
{
    out->x = from->x + dir->x * distance;
    out->y = from->y + dir->y * distance;
    out->z = from->z + dir->z * distance;
}

static __inline__ unsigned int GetGridFlags(const Moby *self)
{
    const MobySeq *seq = &self->type->seqs[self->form];
    unsigned int base = self->flags & 0x1420;
    unsigned int flags = (base | 1) | (seq->solid != 0 ? 0x80 : 0);

    if (seq->unk_10 != 0) {
        flags |= 0x100;
    }
    if (seq->unk_14 != 0) {
        flags |= 0x200;
    }
    if (self->type->mode == 1) {
        flags |= 0x800;
    }
    if ((self->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

int GBEmitter_Init__FP4Moby(Moby *self)
{
    EmitterState *state = self->state;
    EmitterParams *params = self->params;
    unsigned int flags;
    unsigned int i;
    GridPoint min;
    GridPoint max;

    InitEntry(&state->entry, self);
    flags = GetGridFlags(self) | 0x10;
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddEntry(&state->entry, &min, &max, flags, IsLarge(&min, &max));
    }
    self->drawDistance = 30;
    state->targetCount = 0;
    for (i = 0; i < 3; i++) {
        state->targets[i] = 0;
        state->arcs[i][0] = 0;
        state->arcs[i][1] = 0;
        state->arcs[i][2] = 0;
    }
    params->range *= params->range;
    MoveAlong(&state->top, &self->pos, &self->forward, 1.0f);
    state->energyTarget = 0;
    state->sound = G_invalidSoundHandle;
    return 1;
}
