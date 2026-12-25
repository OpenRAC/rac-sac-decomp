/* CasinoGuard_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of a guard's animation step on to his state machine and to his
 * effect callbacks.
 */

struct Moby;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;                     /* 0x00 */
} EffectCallbackManager;

typedef struct CasinoGuardState {
    char pad_000[0xE4];
    StateMachine machine;           /* 0x0E4 */
    char pad_0F8[0x118];
    EffectCallbackManager effects;  /* 0x210 */
} CasinoGuardState;

typedef struct Moby {
    char pad_00[0x58];
    CasinoGuardState *state;        /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void CasinoGuard_PostAnimCallback__FP4Moby(Moby *self)
{
    CasinoGuardState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
