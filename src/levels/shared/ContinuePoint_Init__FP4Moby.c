/* ContinuePoint_Init__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the continue point's state on the first init, resolves its trigger and
 * its enemy wave, and adds the continue point to that wave while the wave counts
 * fewer than 12. The result of resolving the trigger is not used, as in the retail
 * code.
 */

typedef struct TriggerLink {
    int trigger; /* 0x00 */
} TriggerLink;

typedef struct MobyLink {
    struct Moby *moby; /* 0x00 */
} MobyLink;

typedef struct ContinuePointParams {
    TriggerLink trigger; /* 0x00 */
    MobyLink wave; /* 0x04 */
} ContinuePointParams;

typedef struct ContinuePointState {
    int mark; /* 0x00 */
    unsigned char activated; /* 0x04 */
    unsigned char disabled; /* 0x05 */
} ContinuePointState;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char count; /* 0x68 */
} EnemyWaveState;

typedef struct Moby {
    char pad_00[0x54];
    ContinuePointParams *params; /* 0x54 */
    void *state; /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *moby, void (*callback)(Moby *));

int ContinuePoint_Init__FP4Moby(Moby *moby)
{
    ContinuePointParams *params;

    if (g_moby_firstInit) {
        ContinuePointState *state = moby->state;

        state->mark = 0;
        state->activated = 0;
        state->disabled = 0;
    }
    params = moby->params;
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger);
    if (params->wave.moby != 0 && MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)) {
        Moby *wave = params->wave.moby;

        if (((EnemyWaveState *)wave->state)->count < 12) {
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(wave, moby, 0);
        }
    }
    return 1;
}
