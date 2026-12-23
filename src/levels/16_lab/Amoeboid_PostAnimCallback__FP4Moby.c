/* Amoeboid_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the animation callback on to the state machine and the effect callbacks.
 */

typedef struct StateMachine {
    char pad_00[0x1BC];
} StateMachine;

typedef struct EffectCallbackManager {
    void *first;                    /* 0x00 */
} EffectCallbackManager;

typedef struct AmoeboidState {
    char pad_00[0xC8];
    StateMachine machine;           /* 0xC8 */
    EffectCallbackManager effects;  /* 0x284 */
} AmoeboidState;

typedef struct Moby {
    char pad_00[0x58];
    AmoeboidState *state; /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void Amoeboid_PostAnimCallback__FP4Moby(Moby *self)
{
    AmoeboidState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
