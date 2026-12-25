/* Nefarious_PostAnimCallback__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the animation callbacks of the current state and of the effects on the boss;
 * while the suit is in use, also places Klunk for the fight.
 */

typedef struct NefariousParams {
    char pad_00[0x38];
    struct Moby *controller;                /* 0x38 */
} NefariousParams;

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

typedef struct EffectCallbackManager {
    void *head;                             /* 0x00 */
} EffectCallbackManager;

typedef struct NefariousData {
    char pad_00[0x38];
    StateMachine machine;                   /* 0x38 */
    char pad_4C[0x34];
    unsigned char suitActive;               /* 0x80 */
    unsigned char suitActivating;           /* 0x81 */
    char pad_82[0xA];
    EffectCallbackManager effects;          /* 0x8C */
} NefariousData;

typedef struct Moby {
    char pad_00[0x54];
    NefariousParams *params;                /* 0x54 */
    NefariousData *data;                    /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);
extern void FinalBossFightController_SetupKlunkDesiredPosition__FP4Moby(Moby *controller);

static __inline__ int IsSuitActive(const NefariousData *data)
{
    return data->suitActive;
}

static __inline__ int IsSuitActivating(const NefariousData *data)
{
    return data->suitActivating;
}

void Nefarious_PostAnimCallback__FP4Moby(Moby *moby)
{
    NefariousData *data = moby->data;

    PostAnimCallback__12StateMachineP4Moby(&data->machine, moby);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&data->effects, moby);
    if (IsSuitActive(data) || IsSuitActivating(data)) {
        FinalBossFightController_SetupKlunkDesiredPosition__FP4Moby(moby->params->controller);
    }
}
