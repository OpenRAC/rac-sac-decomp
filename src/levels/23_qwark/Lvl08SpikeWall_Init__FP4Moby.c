/* Lvl08SpikeWall_Init__FP4Moby -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the spike wall up: resolves its path and its enemy wave, creates the two
 * actor troupes and picks the start mode from the saved progress of the level.
 * Returns 0 when the path is missing or does not have exactly two points.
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
    int flags;                      /* 0x64 */
} Moby;

/* A resting object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short handle;          /* 0x00, 0xFFFF when not entered */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct ACTOR_Type ACTOR_Type;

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

typedef struct GlobalVars {
    char pad_00[0xF754];
    unsigned char checkpoint;       /* 0xF754 */
    unsigned char hasCheckpoint;    /* 0xF755 */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *vars;               /* 0x00 */
} GlobalVarsRef;

extern GlobalVarsRef pGV;
extern const ACTOR_Type D_L23_00243BB8;
extern const ACTOR_Type D_L23_00243BE0;
extern char D_L23_00340D18[];
extern char D_L23_00340D30[];

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(ACTOR_Troupe *troupe, const ACTOR_Type *type);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*begin)(Moby *));
extern void Lvl08SpikeWall_Begin__FP4Moby(Moby *self);

static __inline__ void InitBounded(WorldGridIntersectResult *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->handle = 0xFFFF;
}

int Lvl08SpikeWall_Init__FP4Moby(Moby *self)
{
    SpikeWallParams *params = self->params;
    SpikeWallState *state = self->state;

    if (!MOBY_InitCurveLink__FP9CurveLink(&params->path) || params->path.curve->pointCount != 2)
        return 0;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0);

    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&state->wall, &D_L23_00243BB8);
    state->wall.owner = self;
    state->wall.unk_20 = D_L23_00340D18;
    state->wall.step = 0;
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&state->spikes, &D_L23_00243BE0);
    state->spikes.owner = self;
    state->spikes.unk_20 = D_L23_00340D30;
    state->spikes.step = 0;
    InitBounded(&state->link, self);

    self->phase = 0;
    if (pGV.vars->hasCheckpoint) {
        if (pGV.vars->checkpoint >= params->openStep)
            self->mode = 1;
        else if (pGV.vars->checkpoint == params->waitStep)
            self->mode = 0;
    }
    if (params->wave.moby != 0) {
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, self, Lvl08SpikeWall_Begin__FP4Moby);
        self->flags &= ~0x10;
    }
    return 1;
}
