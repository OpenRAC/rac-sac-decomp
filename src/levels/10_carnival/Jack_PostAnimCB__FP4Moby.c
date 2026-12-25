/* Jack_PostAnimCB__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of the animation step on to Jack's state machine and to his effects.
 */

typedef struct StateMachine {
    char pad_00[0x7C];
} StateMachine;

typedef struct EffectCallbackManager {
    char pad_00[0x4];
} EffectCallbackManager;

typedef struct JackState {
    char pad_00[0x24];
    StateMachine machine;                       /* 0x24 */
    EffectCallbackManager effects;              /* 0xA0 */
} JackState;

typedef struct Moby {
    char pad_00[0x58];
    JackState *state;                           /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void Jack_PostAnimCB__FP4Moby(Moby *self)
{
    JackState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
