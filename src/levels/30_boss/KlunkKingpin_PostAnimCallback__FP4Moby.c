/* KlunkKingpin_PostAnimCallback__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the posed Kingpin suit on to its state and its effects, and while the suit
 * is active or being activated keeps Klunk placed on it.
 */

typedef struct StateMachine {
    char pad_00[0x18];
} StateMachine;

typedef struct EffectCallbackManager {
    struct EffectCallback *head;    /* 0x00 */
} EffectCallbackManager;

typedef struct KingpinParams {
    char pad_00[0x38];
    struct Moby *controller;        /* 0x38 */
} KingpinParams;

typedef struct KingpinState {
    char pad_00[0x44];
    StateMachine machine;           /* 0x44 */
    char pad_5C[0x78];
    unsigned char active;           /* 0xD4 */
    unsigned char activating;       /* 0xD5 */
    char pad_D6[0xA];
    EffectCallbackManager effects;  /* 0xE0 */
} KingpinState;

typedef struct Moby {
    char pad_00[0x54];
    KingpinParams *params;          /* 0x54 */
    KingpinState *state;            /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self,
                                                            Moby *moby);
extern void FinalBossFightController_SetupKlunkDesiredPosition__FP4Moby(Moby *controller);

static __inline__ int IsActive(const KingpinState *state)
{
    return state->active;
}

static __inline__ int IsActivating(const KingpinState *state)
{
    return state->activating;
}

void KlunkKingpin_PostAnimCallback__FP4Moby(Moby *self)
{
    KingpinState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
    if (IsActive(state) || IsActivating(state))
        FinalBossFightController_SetupKlunkDesiredPosition__FP4Moby(self->params->controller);
}
