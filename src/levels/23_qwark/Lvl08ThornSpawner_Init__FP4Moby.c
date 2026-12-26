/* Lvl08ThornSpawner_Init__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of a thorn spawner and registers it with its enemy wave
 * while that wave still has room.
 */

typedef struct TriggerLink {
    int trigger; /* 0x00 */
} TriggerLink;

typedef struct WaveState {
    char pad_00[0x68];
    unsigned char count; /* 0x68 */
} WaveState;

typedef struct Moby {
    char pad_00[0x54];
    void *params; /* 0x54 */
    void *state;  /* 0x58 */
} Moby;

typedef struct MobyLink {
    Moby *moby; /* 0x00 */
} MobyLink;

typedef struct ThornSpawnerParams {
    TriggerLink trigger; /* 0x00 */
    MobyLink clamp;      /* 0x04 */
    char pad_08[4];
    MobyLink wave;       /* 0x0C */
} ThornSpawnerParams;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*callback)(Moby *));

int Lvl08ThornSpawner_Init__FP4Moby(Moby *moby)
{
    ThornSpawnerParams *params = moby->params;

    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger)) {
        return 0;
    }
    MOBY_InitMobyLink__FP8MobyLinkb(&params->clamp, 0);
    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)) {
        WaveState *wave = params->wave.moby->state;

        if (wave->count < 12) {
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, moby, 0);
        }
    }
    return 1;
}
