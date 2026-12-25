/* ArenaMaceGladiator_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the post-animation callbacks of the mace gladiator's state machine and of
 * its effect manager.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

typedef struct EffectCallbackManager {
    int field_00;                   /* 0x00 */
} EffectCallbackManager;

typedef struct ArenaMaceGladiatorState {
    char pad_00[0x30];
    StateMachine machine;           /* 0x030 */
    char pad_44[0x30C];
    EffectCallbackManager effects;  /* 0x350 */
} ArenaMaceGladiatorState;

typedef struct Moby {
    char pad_00[0x58];
    ArenaMaceGladiatorState *state; /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void ArenaMaceGladiator_PostAnimCallback__FP4Moby(Moby *self)
{
    ArenaMaceGladiatorState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
