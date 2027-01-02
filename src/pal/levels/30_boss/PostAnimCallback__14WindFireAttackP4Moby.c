/* PostAnimCallback__14WindFireAttackP4Moby -- 952 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the wind vortex around the kingpin and emits fire from the tip of his
 * cane towards the front of each wall of flames that is still spreading.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct KingpinState {
    char pad_00[0x58];
    int anim;                               /* 0x58 */
} KingpinState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x1C];
    KingpinState *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct FireWall {
    Moby *moby;                             /* 0x00 */
    int time;                               /* 0x04 */
} FireWall;

typedef struct VortexData {
    char pad_000[0x2F4];
} VortexData;

typedef struct WindFireData {
    int shotDelay;                          /* 0x000 */
    int timer;                              /* 0x004 */
    VEC3 *startPos;                         /* 0x008 */
    unsigned char active;                   /* 0x00C */
    FireWall walls[10];                     /* 0x010 */
    float emission;                         /* 0x060 */
    int wallCount;                          /* 0x064 */
    VEC2 prediction;                        /* 0x068 */
    VortexData vortex;                      /* 0x070 */
    int windTimer;                          /* 0x364 */
    int sound;                              /* 0x368 */
} WindFireData;

typedef struct KingpinContext {
    char pad_00[0xC];
    WindFireData *data;                     /* 0x0C */
    Moby *moby;                             /* 0x10 */
} KingpinContext;

typedef struct WindFireAttack {
    int unk_00;                             /* 0x00 */
    KingpinContext *context;                /* 0x04 */
} WindFireAttack;

typedef struct GENPAR_KingpinCaneFireConfig GENPAR_KingpinCaneFireConfig;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX;                             /* 0x00 */
    VEC3 axisY;                             /* 0x0C */
    VEC3 axisZ;                             /* 0x18 */
    VEC3 apex;                              /* 0x24 */
    float spread;                           /* 0x30 */
    float minDistance;                      /* 0x34 */
    float maxDistance;                      /* 0x38 */
    float minTurn;                          /* 0x3C */
    float maxTurn;                          /* 0x40 */
    float distanceScale;                    /* 0x44 */
    float spreadScale;                      /* 0x48 */
    float turnScale;                        /* 0x4C */
} GENPAR_ConeVolume;

/* The fire and the place it starts from. */
typedef struct FireEmitter {
    const GENPAR_KingpinCaneFireConfig *config; /* 0x00 */
    const GENPAR_ConeVolume *volume;        /* 0x04 */
    const VEC3 *velocity;                   /* 0x08 */
} FireEmitter;

extern const VEC3 G_ZeroVector;
extern const GENPAR_KingpinCaneFireConfig D_L30_0025DA18;
extern int D_L30_0025D9B8;

extern float sqrtf(float x);
extern float floorf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern void SuckCannonVortex_Draw__FP10VortexDataPC4VEC3P4Moby(VortexData *vortex, const VEC3 *pos, Moby *moby);
extern const VEC3 *FlameWall_GetFlamePosition__FP4Mobyi(Moby *moby, int index);
extern void GENPAR_KingpinCaneFireEmit__FiPC28GENPAR_KingpinCaneFireConfigPC17GENPAR_ConeVolumePC4VEC3iff(int system, const GENPAR_KingpinCaneFireConfig *config, const GENPAR_ConeVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep);

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

/* Finds the flame that the fire has reached after this time, at most the last
 * one. Like the C++ min, it returns a reference to one of the two values. */
static __inline__ const int *GetStep(const int *last, int *index, float time)
{
    *index = (int)(time / 0.366666645f * 8.0f + 0.5f);
    return Min(last, index);
}

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.53674316e-07f)) {
        float inv = 1.0f / sqrtf(lenSq);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

/* Turns the cone along its axis. */
static __inline__ void SetAxes(GENPAR_ConeVolume *volume)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&volume->axisX, &volume->axisY, &volume->axisZ);
}

/* Emits amount particles, spread evenly over the frame. */
static __inline__ void EmitFire(int system, const FireEmitter *emitter, float *emission, float amount)
{
    float timeStep = amount != 0.0f ? 1.0f / amount : 0.0f;
    float previous = *emission;
    float total = previous + amount;
    float whole = floorf(total);

    if (whole > 0.0f) {
        GENPAR_KingpinCaneFireEmit__FiPC28GENPAR_KingpinCaneFireConfigPC17GENPAR_ConeVolumePC4VEC3iff(system, emitter->config, emitter->volume, emitter->velocity, (int)whole, (1.0f - previous) * timeStep, timeStep);
        *emission = total - whole;
    } else {
        *emission = total;
    }
}

void PostAnimCallback__14WindFireAttackP4Moby(WindFireAttack *self, Moby *moby)
{
    WindFireData *data = self->context->data;
    KingpinState *state = self->context->moby->state;
    int i;

    if (moby->flags & 8) {
        return;
    }
    if (data->active && state->anim != 0x12) {
        SuckCannonVortex_Draw__FP10VortexDataPC4VEC3P4Moby(&data->vortex, &moby->pos, 0);
    }
    for (i = 0; i < data->wallCount; i++) {
        if (data->walls[i].moby != 0 && data->walls[i].time < 20) {
            VEC3 tip;
            FireEmitter emitter;
            GENPAR_ConeVolume volume;
            float time;
            int last;
            int index;

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &tip, 0x1F, 1, 0);
            time = data->walls[i].time * (1.0f / 25.0f);
            if (time < 0.0f) {
                return;
            }
            last = 7;
            Subtract(&volume.axisZ, FlameWall_GetFlamePosition__FP4Mobyi(data->walls[i].moby, *GetStep(&last, &index, time)), &tip);
            Normalize(&volume.axisZ);
            SetAxes(&volume);
            SetVec3(&volume.apex, tip.x, tip.y, tip.z);
            volume.spread = 0.785398185f;
            volume.minDistance = 0.0f;
            volume.maxDistance = 0.25f;
            volume.minTurn = -3.14159274f;
            volume.maxTurn = 3.14159274f;
            volume.distanceScale = 0.25f / 2147483648.0f;
            volume.spreadScale = 0.785398185f / 2147483648.0f;
            volume.turnScale = 6.28318548f / 2147483648.0f;

            emitter.volume = &volume;
            emitter.config = &D_L30_0025DA18;
            emitter.velocity = &G_ZeroVector;
            EmitFire(D_L30_0025D9B8, &emitter, &data->emission, 500.0f * (1.0f / 25.0f));
            data->walls[i].time++;
        }
    }
}
