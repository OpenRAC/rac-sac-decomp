/* GCSCORVETTE_IdleStateUpdate__FPv -- 724 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs a corvette's idle state: it follows its target, launches the next wave
 * when the delay runs out, and leaves once enough damage has been taken.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSCORVETTE_IdleStateEnter__FPv.c.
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
    char pad_04[0x38];
    float inactiveStart;                    /* 0x3C */
    float inactiveEnd;                      /* 0x40 */
    int wave;                               /* 0x44 */
    int count;                              /* 0x48 */
    float firstDelay;                       /* 0x4C */
    float delay;                            /* 0x50 */
    unsigned char wrap;                     /* 0x54 */
    float activeStart;                      /* 0x58 */
    float activeEnd;                        /* 0x5C */
} Config;

typedef struct Actor {
    struct Actor *next;                     /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008[4];
    unsigned char launching;                /* 0x00C */
    unsigned char breathing;                /* 0x00D */
    float launchTimer;                      /* 0x010 */
    int launched;                           /* 0x014 */
    float breatherTimer;                    /* 0x018 */
    char pad_01C[0x20];
    MATRIX43 base;                          /* 0x03C */
    MATRIX43 motion;                        /* 0x06C */
    MATRIX43 world;                         /* 0x09C */
    MATRIX43 centred;                       /* 0x0CC */
    MATRIX43 modelMatrix;                   /* 0x0FC */
    char pad_12C[0x134];
    float scale;                            /* 0x260 */
    float timer;                            /* 0x264 */
    float duration;                         /* 0x268 */
    char pad_26C[0x19C];
    const WaveConfig *launcherWave;         /* 0x408 */
    char pad_40C[0x24];
    const Config *config;                   /* 0x430 */
} Actor;

typedef struct StateInfo {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    void (*enter)(Actor *self);             /* 0x08 */
    void (*exit)(Actor *self);              /* 0x0C */
    int unk_10;                             /* 0x10 */
    void (*postAnimate)(Actor *self);       /* 0x14 */
    int unk_18;                             /* 0x18 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

extern StateTable D_L24_0025B6B0[];
extern VEC3 D_L24_003A2EC8;
extern WaveConfig g_gcs_waveDefaults[];
extern WaveConfig D_L24_00378EB0[];
extern GcsState g_gcs;
extern VEC3 D_L24_0025AF88;
extern char D_L24_003A43D0[];

extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a,
    const MATRIX43 *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m,
    float x, float y, float z);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(MATRIX43 *out, int op,
    const MATRIX43 *m, float x, float y, float z);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op,
    const MATRIX43 *m, float x, float y, float z);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *model, int index);
extern void GCSCORVETTE_LookAtTargetAndUpdate__FP17GCSCORVETTE_ActorPC4VEC3(Actor *self,
    const VEC3 *target);
extern void GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff(Actor *self, int mask,
    float start, float end);
extern void GCSCORVETTE_OpenLauncher__FP17GCSCORVETTE_Actor18GCSCORVETTE_DoorIDPC14GCS_WaveConfigiibi(
    Actor *self, int door, const WaveConfig *wave, int first, int count, int wrap, int tag);
extern void GCSCORVETTE_IdleStartBreather__FP17GCSCORVETTE_Actor(Actor *self);
extern void GCSCORVETTE_IdleStopBreather__FP17GCSCORVETTE_Actor(Actor *self);

static __inline__ void ChangeState(Actor *self, int state)
{
    const StateInfo *info = &D_L24_0025B6B0[self->config->type].states[self->state];

    if (info->exit != 0) {
        info->exit(self);
    }
    self->state = state;
    info = &D_L24_0025B6B0[self->config->type].states[state];
    if (info->enter != 0) {
        info->enter(self);
    }
}

/* Rebuilds the world and model matrices from the local motion. */
static __inline__ void UpdateMatrices(Actor *self)
{
    float baseScale;

    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&self->world, &self->motion, &self->base);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &self->world,
        self->scale, self->scale, self->scale);
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(&self->centred, 0, &self->world,
        D_L24_0025AF88.x, D_L24_0025AF88.y, D_L24_0025AF88.z);
    baseScale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L24_003A43D0, 0);
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(&self->modelMatrix, 0, &self->centred,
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

void GCSCORVETTE_IdleStateUpdate__FPv(Actor *self)
{
    const Config *config = self->config;

    GCSCORVETTE_LookAtTargetAndUpdate__FP17GCSCORVETTE_ActorPC4VEC3(self, &D_L24_003A2EC8);
    UpdateMatrices(self);

    if (self->duration > 0.0f && self->timer >= self->duration) {
        ChangeState(self, 1);
        return;
    }
    if (self->launcherWave == 0) {
        if (self->launching) {
            self->launching = 0;
            self->launchTimer = config->delay;
            GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff(self, 0xFC,
                config->inactiveStart, config->inactiveEnd);
        }
        self->launchTimer -= 1.0f;
        if (self->launchTimer <= 0.0f) {
            self->launching = 1;
            GCSCORVETTE_OpenLauncher__FP17GCSCORVETTE_Actor18GCSCORVETTE_DoorIDPC14GCS_WaveConfigiibi(
                self, 0, FindWave(config->wave), self->launched, config->count, config->wrap, 1);
            self->launched += config->count;
            GCSCORVETTE_IdleStopBreather__FP17GCSCORVETTE_Actor(self);
            GCSCORVETTE_SetActiveTurrets__FP17GCSCORVETTE_Actoriff(self, 3,
                config->activeStart, config->activeEnd);
        }
    }
    if (!self->launching) {
        self->breatherTimer -= 1.0f;
        if (self->breatherTimer < 0.0f) {
            if (self->breathing) {
                GCSCORVETTE_IdleStopBreather__FP17GCSCORVETTE_Actor(self);
            } else {
                GCSCORVETTE_IdleStartBreather__FP17GCSCORVETTE_Actor(self);
            }
        }
    }
}
