/* Lvl08SpikeWall_Begin__FP4Moby -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the spike wall. A raised wall begins to close: it warns the player if asked
 * to, enters the world grid and plays its sound; an open one plays the other sound.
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

typedef struct Curve {
    char pad_00[0x14];
    unsigned short pointCount;      /* 0x14 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                   /* 0x00 */
} CurveLink;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct SpikeWallParams {
    CurveLink path;                 /* 0x00 */
    MobyLink wave;                  /* 0x04 */
    int openStep;                   /* 0x08 */
    int waitStep;                   /* 0x0C */
    unsigned char showHelp;         /* 0x10 */
} SpikeWallParams;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern void KudzuHelp_AlertSpikeWallBlockedPlayer__Fv(void);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
    const void *pos, float volume, float pitch, int flag, float f2, float f3, float f4);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertBounded(WorldGridIntersectResult *link, const VEC3 *min,
                                 const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link,
        min, max, attributes);
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddBounded(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertBounded(link, &min, &max, attributes, SelectGrid(&min, &max));
}

void Lvl08SpikeWall_Begin__FP4Moby(Moby *self)
{
    SpikeWallParams *params = self->params;
    SpikeWallState *state = self->state;

    if (self->mode == 0) {
        if (params->showHelp)
            KudzuHelp_AlertSpikeWallBlockedPlayer__Fv();
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x873C157C, &self->matrix.row[3],
            1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        AddBounded(&state->link, 0x90);
        state->wall.step = 2;
    } else if (self->mode == 1) {
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x29BE4363, &self->matrix.row[3],
            1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        state->wall.step = 3;
    }
    self->phase = 2;
    self->flags |= 0x20;
}
