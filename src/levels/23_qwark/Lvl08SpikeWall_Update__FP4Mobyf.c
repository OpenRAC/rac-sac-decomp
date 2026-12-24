/* Lvl08SpikeWall_Update__FP4Mobyf -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises or lowers the spike wall when the level reaches its checkpoints, takes it
 * out of the world grid once it is down, and shakes the camera while it moves
 * near the player. The raising and the lowering test both start the movement with
 * the same call: the retail code has a separate test for each, reading the
 * checkpoint again for the second, and one shared call.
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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    int target;                     /* 0x70 */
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
    WorldGridIntersectResult link;  /* 0x00 */
    ACTOR_Troupe wall;              /* 0x08 */
    ACTOR_Troupe spikes;            /* 0x30 */
} SpikeWallState;

typedef struct SpikeWallParams {
    void *path;                     /* 0x00 */
    void *wave;                     /* 0x04 */
    int openStep;                   /* 0x08 */
    int waitStep;                   /* 0x0C */
} SpikeWallParams;

typedef struct GlobalVars {
    char pad_00[0xF754];
    unsigned char checkpoint;       /* 0xF754 */
    unsigned char hasCheckpoint;    /* 0xF755 */
} GlobalVars;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct GlobalVarsRef {
    GlobalVars *vars;               /* 0x00 */
} GlobalVarsRef;

extern GlobalVarsRef pGV;
extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int handle);
extern void Lvl08SpikeWall_Initialize__FP4Moby(Moby *self);
extern void Lvl08SpikeWall_Begin__FP4Moby(Moby *self);
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern void CAMSHAKE_RandomImpulse__Fff(float strength, float time);

static __inline__ void RemoveBounded(WorldGrid *grid, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ float FlatDistanceSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void Lvl08SpikeWall_Update__FP4Mobyf(Moby *self, float dt)
{
    SpikeWallParams *params = self->params;
    SpikeWallState *state = self->state;

    if (self->phase == 0) {
        Lvl08SpikeWall_Initialize__FP4Moby(self);
        self->phase = 1;
    } else if (self->phase == 1) {
        if (pGV.vars->hasCheckpoint) {
            if (self->mode == 0 && pGV.vars->checkpoint >= params->openStep)
                Lvl08SpikeWall_Begin__FP4Moby(self);
            else if (self->mode == 1 && pGV.vars->checkpoint == params->waitStep)
                Lvl08SpikeWall_Begin__FP4Moby(self);
        }
    } else if (self->phase == 2) {
        if (self->mode == 0) {
            if (state->wall.step == 0) {
                self->phase = 1;
                self->mode = 1;
            }
        } else if (self->mode == 1) {
            if (state->wall.step == 0) {
                RemoveBounded(&G_dynaGrid[state->link.grid], &state->link.handle);
                self->phase = 1;
                self->mode = 0;
            }
        }
        if (state->wall.step == 1 || state->wall.step == 4) {
            if (FlatDistanceSq(GAMETARGET_GetTargetPos__Fv(), (const VEC3 *)&self->matrix.row[3])
                <= 35.0f * 35.0f)
                CAMSHAKE_RandomImpulse__Fff(3.0f, 5.0f);
        }
    }
}
