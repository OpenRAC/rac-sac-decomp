/* OperaEye_Init__FP4Moby -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises an opera eye: joins its enemy wave, or spawns at once when it has none,
 * and picks a random starting time.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char count;            /* 0x68 */
} EnemyWaveState;

typedef struct OperaEyeParams {
    MobyLink wave;                  /* 0x00 */
} OperaEyeParams;

typedef struct OperaEyeState {
    float timer;                    /* 0x00 */
} OperaEyeState;

typedef struct FloatRange {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
} FloatRange;

struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    OperaEyeParams *params;         /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    int target;                     /* 0x70 */
    char pad_74[2];
    unsigned char drawDistance;     /* 0x76 */
};

#define ENEMY_WAVE_MAX 12

extern const FloatRange D_L18_0024CCA8;
extern int rand(void);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *));
extern void OperaEye_SpawnInWave__FP4Moby(Moby *self);

/* Adds an enemy to its wave while there is room; without a wave it spawns at once. */
static __inline__ void JoinWave(Moby *enemy, MobyLink *link, void (*spawn)(Moby *))
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        if (((EnemyWaveState *)link->moby->state)->count < ENEMY_WAVE_MAX)
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(link->moby, enemy, spawn);
    } else if (spawn) {
        spawn(enemy);
    }
}

static __inline__ float RandomFloat(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

int OperaEye_Init__FP4Moby(Moby *self)
{
    OperaEyeParams *params = self->params;
    OperaEyeState *state = (OperaEyeState *)self->state;

    self->target = 0;
    self->phase = 0;
    JoinWave(self, &params->wave, OperaEye_SpawnInWave__FP4Moby);
    self->drawDistance = 200;
    state->timer = RandomFloat(D_L18_0024CCA8.min, D_L18_0024CCA8.max);
    return 1;
}
