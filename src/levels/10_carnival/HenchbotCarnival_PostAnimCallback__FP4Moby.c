/* HenchbotCarnival_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of the animation update to the henchbot's state machine and
 * to its effects.
 */

typedef struct StateMachine {
    int unk_00;
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;
} EffectCallbackManager;

typedef struct HenchbotState {
    char pad_000[0x58];
    StateMachine machine;           /* 0x058 */
    char pad_05C[0x164];
    EffectCallbackManager effects;  /* 0x1C0 */
} HenchbotState;

typedef struct Moby {
    char pad_00[0x58];
    HenchbotState *state;           /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self,
                                                            Moby *moby);

void HenchbotCarnival_PostAnimCallback__FP4Moby(Moby *self)
{
    HenchbotState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
