/* WaveRespawner_Init__FP4Moby -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the respawner and adds it to the enemy waves that it
 * serves and that stop it.
 */

struct Moby;

typedef struct MobyLink {
    struct Moby *moby;          /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    struct Trigger *trigger;    /* 0x00 */
} TriggerLink;

typedef struct WaveRespawnerParams {
    MobyLink wave;              /* 0x00 */
    MobyLink stopper;           /* 0x04 */
    MobyLink counter;           /* 0x08 */
    unsigned int maxAlive;      /* 0x0C */
    float delay;                /* 0x10 */
    TriggerLink trigger;        /* 0x14 */
    char pad_18[0x20 - 0x18];
    MobyLink enemies[8];        /* 0x20 */
} WaveRespawnerParams;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char count;        /* 0x68 */
} EnemyWaveState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x54 - 0x44];
    WaveRespawnerParams *params;    /* 0x54 */
    EnemyWaveState *state;      /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                /* 0x70 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*callback)(Moby *moby));
extern void WaveRespawner_Stop__FP4Moby(Moby *moby);

int WaveRespawner_Init__FP4Moby(Moby *moby)
{
    WaveRespawnerParams *params = moby->params;
    unsigned int i;

    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)) {
        if (params->wave.moby->state->count < 12) {
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, moby, 0);
        }
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->stopper, 0);
    if (params->stopper.moby != 0 && params->stopper.moby->type->id == 0x1338F3CE) {
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->stopper.moby, moby, WaveRespawner_Stop__FP4Moby);
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->counter, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger);
    for (i = 0; i < 8; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->enemies[i], 0);
    }
    moby->timer = 0.0f;
    return 1;
}
