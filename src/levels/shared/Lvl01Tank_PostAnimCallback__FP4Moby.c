/* Lvl01Tank_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the call after animation on to the tank's state machine and its effects.
 */

typedef struct StateMachine {
    char pad_00[0x2C4];
} StateMachine;

typedef struct EffectCallbackManager {
    void *head;                     /* 0x00 */
} EffectCallbackManager;

typedef struct TankState {
    char pad_000[0x20];
    StateMachine machine;           /* 0x020 */
    EffectCallbackManager effects;  /* 0x2E4 */
} TankState;

typedef struct Moby {
    char pad_00[0x58];
    TankState *state;               /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self,
                                                            Moby *moby);

void Lvl01Tank_PostAnimCallback__FP4Moby(Moby *self)
{
    TankState *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
