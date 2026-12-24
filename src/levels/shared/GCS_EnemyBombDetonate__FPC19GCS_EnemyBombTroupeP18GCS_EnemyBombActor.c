/* GCS_EnemyBombDetonate__FPC19GCS_EnemyBombTroupeP18GCS_EnemyBombActor -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows up an enemy bomb: sets off its fireworks and, if its timer is above -1, shakes the camera and
 * emits the rings of the blast.
 *
 * The original stores the phase left over after the rings and never reads it again; the store is
 * kept as the retail code performs it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];                            /* 0x00 */
} MATRIX43;

typedef struct GCSPAR_RingEmitterConfig {
    char pad_00[0x40];
} GCSPAR_RingEmitterConfig;

typedef struct GCSPAR_RingEmitter {
    const MATRIX43 *matrix;                 /* 0x00 */
    const GCSPAR_RingEmitterConfig *config; /* 0x04 */
} GCSPAR_RingEmitter;

typedef struct GCS_EnemyBombConfig {
    char pad_00[0x3C];
    unsigned int firecracker;               /* 0x3C */
    char pad_40[8];
    float shakeInner;                       /* 0x48 */
    float shakeOuter;                       /* 0x4C */
    float shake[4];                         /* 0x50 */
    char pad_60[0x98];
    float ringTimeMin;                      /* 0xF8 */
    float ringTimeMax;                      /* 0xFC */
    float ringRate;                         /* 0x100 */
    GCSPAR_RingEmitterConfig ring;          /* 0x104 */
} GCS_EnemyBombConfig;

typedef struct GCS_EnemyBombTroupe {
    char pad_00[0x24];
    const GCS_EnemyBombConfig *config;      /* 0x24 */
    char pad_28[0x20];
    int ringSystem;                         /* 0x48 */
} GCS_EnemyBombTroupe;

typedef struct GCS_EnemyBombActor {
    MATRIX43 matrix;                        /* 0x00 */
    float timer;                            /* 0x30 */
} GCS_EnemyBombActor;

extern int rand(void);
extern float floorf(float x);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3 *pos, float innerSq, float outerSq, float a, float b, float c, float d);
extern void EmitParticles__FiPC18GCSPAR_RingEmitteriff(int system, const GCSPAR_RingEmitter *emitter, int count, float start, float step);

/* A random number from 0 to 1. */
static __inline__ float Random(void)
{
    return (float)rand() * 4.6566128730773926e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

/* Emits the rings due in a stretch of time; the phase keeps the fraction of a ring left over. */
static __inline__ void EmitRings(int system, float *phase, const GCSPAR_RingEmitter *emitter, const float *ratePerTime, float time)
{
    float rate = *ratePerTime;
    float step;
    float start;
    float end;
    float count;

    if (rate != 0.0f)
        step = 1.0f / rate;
    else
        step = 0.0f;
    start = *phase;
    end = start + rate * time;
    count = floorf(end);
    if (count > 0.0f) {
        EmitParticles__FiPC18GCSPAR_RingEmitteriff(system, emitter, (int)count, (1.0f - start) * step, step);
        *phase = end - count;
    } else {
        *phase = end;
    }
}

void GCS_EnemyBombDetonate__FPC19GCS_EnemyBombTroupeP18GCS_EnemyBombActor(const GCS_EnemyBombTroupe *troupe, GCS_EnemyBombActor *bomb)
{
    const GCS_EnemyBombConfig *config = troupe->config;

    GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(config->firecracker, &bomb->matrix.row[3]);
    if (bomb->timer > -1.0f) {
        GCSPAR_RingEmitter emitter;
        float time, phase;

        CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(&bomb->matrix.row[3], config->shakeInner * config->shakeInner,
            config->shakeOuter * config->shakeOuter, config->shake[0], config->shake[1], config->shake[2], config->shake[3]);
        emitter.matrix = &bomb->matrix;
        emitter.config = &config->ring;
        time = RandomRange(config->ringTimeMin, config->ringTimeMax);
        phase = Random();
        EmitRings(troupe->ringSystem, &phase, &emitter, &config->ringRate, time);
    }
}
