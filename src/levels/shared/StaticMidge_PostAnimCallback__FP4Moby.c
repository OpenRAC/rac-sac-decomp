/* StaticMidge_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of the animation update on to the state machine and to the effect
 * callbacks.
 */

typedef struct StateMachine {
    char pad_00[0x39C];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;                     /* 0x00 */
} EffectCallbackManager;

typedef struct StaticMidgeState {
    char pad_00[0x58];
    StateMachine machine;           /* 0x058 */
    EffectCallbackManager effects;  /* 0x3F4 */
} StaticMidgeState;

typedef struct Moby {
    char pad_00[0x58];
    StaticMidgeState *state;        /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self,
                                                            Moby *moby);

void StaticMidge_PostAnimCallback__FP4Moby(Moby *self)
{
    StaticMidgeState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
