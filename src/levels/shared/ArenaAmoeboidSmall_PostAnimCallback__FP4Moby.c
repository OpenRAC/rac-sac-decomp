/* ArenaAmoeboidSmall_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of the animation update on to the amoeboid's state machine and to
 * its effect callbacks.
 */

struct Moby;

typedef struct StateMachine {
    char pad_00[0x234];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;
} EffectCallbackManager;

typedef struct AmoeboidState {
    char pad_00[0x50];
    StateMachine machine;           /* 0x50 */
    EffectCallbackManager effects;  /* 0x284 */
} AmoeboidState;

typedef struct Moby {
    char pad_00[0x58];
    AmoeboidState *state;           /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void ArenaAmoeboidSmall_PostAnimCallback__FP4Moby(Moby *self)
{
    AmoeboidState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
