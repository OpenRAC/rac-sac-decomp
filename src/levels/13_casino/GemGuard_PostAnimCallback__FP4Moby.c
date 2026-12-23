/* GemGuard_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of the animation update on to the guard's state machine and to
 * its effect callbacks.
 */

typedef struct StateMachine {
    char pad_00[0xB0];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;
} EffectCallbackManager;

typedef struct GemGuardState {
    char pad_00[0x70];
    StateMachine machine;           /* 0x70 */
    EffectCallbackManager effects;  /* 0x120 */
} GemGuardState;

typedef struct Moby {
    char pad_00[0x58];
    GemGuardState *state;           /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void GemGuard_PostAnimCallback__FP4Moby(Moby *self)
{
    GemGuardState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
