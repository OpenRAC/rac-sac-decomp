/* OperaAlienMedium_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of the medium opera alien's animation update on to its state machine
 * and to its effects.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;                     /* 0x00 */
} EffectCallbackManager;

typedef struct EnemyState {
    char pad_00[0x38];
    StateMachine machine;           /* 0x38 */
    EffectCallbackManager effects;  /* 0x4C */
} EnemyState;

typedef struct Moby {
    char pad_00[0x58];
    EnemyState *state;              /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void OperaAlienMedium_PostAnimCallback__FP4Moby(Moby *self)
{
    EnemyState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
