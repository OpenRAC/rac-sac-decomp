/* ArenaAmoeboid_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of the animation update on to the amoeboid's state machine and to
 * its effect callbacks.
 */

struct Moby;

typedef struct StateMachine {
    char pad_00[0x13C];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;
} EffectCallbackManager;

typedef struct AmoeboidState {
    char pad_00[0xA4];
    StateMachine machine;           /* 0xA4 */
    char pad_1E0[0x1F8];
    EffectCallbackManager effects;  /* 0x3D8 */
} AmoeboidState;

typedef struct Moby {
    char pad_00[0x58];
    AmoeboidState *state;           /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void ArenaAmoeboid_PostAnimCallback__FP4Moby(Moby *self)
{
    AmoeboidState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
