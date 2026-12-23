/* GCSMEGAROCK_IdleStateUpdate__FPv -- 844 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs a megarock ship's idle state: it counts its timers down, keeps its aim,
 * launches the next wave when the delay runs out, and leaves the state when the
 * ship is beaten or its time is over.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSCORVETTE_IdleStateUpdate__FPv.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[3];
    VEC3 pos;
} MATRIX43;

typedef struct WaveConfig {
    char pad_00[0x9C];
} WaveConfig;

typedef struct WaveLookup {
    int index;                              /* 0x00 */
    char pad_04[8];
} WaveLookup;

typedef struct GcsState {
    char pad_00[0x4103C];
    WaveLookup lookup[1024];                /* 0x4103C */
} GcsState;

typedef struct Config {
    int type;                               /* 0x00 */
    char pad_04[0xC];
    int nextState;                          /* 0x10 */
    char pad_14[0xC0];
    int wave;                               /* 0xD4 */
    int count;                              /* 0xD8 */
    char pad_DC[4];
    float delay;                            /* 0xE0 */
    unsigned char wrap;                     /* 0xE4 */
} Config;

typedef struct Actor {
    struct Actor *next;                     /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008[4];
    float timers[4];                        /* 0x00C */
    float launchTimer;                      /* 0x01C */
    float stateTimer;                       /* 0x020 */
    int launched;                           /* 0x024 */
    unsigned char launching;                /* 0x028 */
    char pad_029[0x1F];
    VEC3 aimOffset;                         /* 0x048 */
    char pad_054[0x154];
    MATRIX43 base;                          /* 0x1A8 */
    MATRIX43 motion;                        /* 0x1D8 */
    MATRIX43 world;                         /* 0x208 */
    MATRIX43 modelMatrix;                   /* 0x238 */
    char pad_268[0x138];
    float scale;                            /* 0x3A0 */
    float unk_3A4;                          /* 0x3A4 */
    char pad_3A8[0x1E8];
    const WaveConfig *launcherWave;         /* 0x590 */
    char pad_594[0x10];
    const Config *config;                   /* 0x5A4 */
} Actor;

typedef struct StateInfo {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    void (*enter)(Actor *self);             /* 0x08 */
    void (*exit)(Actor *self);              /* 0x0C */
    int unk_10[3];                          /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

extern StateTable D_L24_0025C040[];
extern VEC3 D_L24_0025BBA0;
extern char D_L24_003A4A98[];
extern WaveConfig g_gcs_waveDefaults[];
extern WaveConfig D_L24_00378EB0[];
extern GcsState g_gcs;

extern void GCSMEGAROCK_AimAtTargetAndUpdate__FP17GCSMEGAROCK_ActorPC4VEC3(Actor *self,
    const VEC3 *target);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a,
    const MATRIX43 *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m,
    float x, float y, float z);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(MATRIX43 *out, int op,
    const MATRIX43 *m, float x, float y, float z);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *model, int index);
extern void GCSMEGAROCK_OpenLauncher__FP17GCSMEGAROCK_Actor18GCSMEGAROCK_DoorIDPC14GCS_WaveConfigiibi(
    Actor *self, int door, const WaveConfig *wave, int first, int count, int wrap, int tag);

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void ChangeState(Actor *self, int state)
{
    const StateInfo *from = &D_L24_0025C040[self->config->type].states[self->state];
    const StateInfo *to;

    if (from->exit != 0) {
        from->exit(self);
    }
    self->state = state;
    to = &D_L24_0025C040[self->config->type].states[state];
    if (to->enter != 0) {
        to->enter(self);
    }
}

/* Rebuilds the world and model matrices from the local motion. */
static __inline__ void UpdateMatrices(Actor *self)
{
    float baseScale;

    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&self->world, &self->motion, &self->base);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &self->world,
        self->scale, self->scale, self->scale);
    baseScale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L24_003A4A98, 0);
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(&self->modelMatrix, 0, &self->world,
        D_L24_0025BBA0.x, D_L24_0025BBA0.y, D_L24_0025BBA0.z);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &self->modelMatrix,
        baseScale, baseScale, baseScale);
}

/* The first waves are built in, the others belong to the level. */
static __inline__ const WaveConfig *FindWave(int index)
{
    if (index < 0) {
        return 0;
    }
    if (index < 11) {
        return &g_gcs_waveDefaults[index];
    }
    index -= 11;
    if (g_gcs.lookup[index].index == -1) {
        return 0;
    }
    return &D_L24_00378EB0[index];
}

void GCSMEGAROCK_IdleStateUpdate__FPv(Actor *self)
{
    const Config *config = self->config;
    VEC3 target;
    int i;

    for (i = 0; i < 4; i++) {
        self->timers[i] -= 1.0f;
    }
    VEC_Add(&target, &self->world.pos, &self->aimOffset);
    GCSMEGAROCK_AimAtTargetAndUpdate__FP17GCSMEGAROCK_ActorPC4VEC3(self, &target);
    UpdateMatrices(self);

    if (self->unk_3A4 < 0.0f) {
        ChangeState(self, config->nextState);
        return;
    }
    if (self->launcherWave == 0) {
        if (self->launching) {
            self->launching = 0;
            self->launchTimer = config->delay;
        }
        self->launchTimer -= 1.0f;
        if (self->launchTimer <= 0.0f) {
            self->launching = 1;
            GCSMEGAROCK_OpenLauncher__FP17GCSMEGAROCK_Actor18GCSMEGAROCK_DoorIDPC14GCS_WaveConfigiibi(
                self, 0, FindWave(config->wave), self->launched, config->count, config->wrap, 1);
            self->launched += config->count;
        }
    }
    self->stateTimer -= 1.0f;
    if (self->stateTimer <= 0.0f) {
        ChangeState(self, 4);
    }
}
