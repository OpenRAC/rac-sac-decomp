/* ArenaTyranoid_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of the enemy's animation step to its state machine and to its effects.
 */

typedef struct StateMachine {
    char pad_00[0x298];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;
} EffectCallbackManager;

typedef struct TyranoidState {
    char pad_00[0x84];
    StateMachine machine;           /* 0x084 */
    EffectCallbackManager effects;  /* 0x31C */
} TyranoidState;

typedef struct Moby {
    char pad_00[0x58];
    TyranoidState *state;           /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void ArenaTyranoid_PostAnimCallback__FP4Moby(Moby *self)
{
    TyranoidState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
