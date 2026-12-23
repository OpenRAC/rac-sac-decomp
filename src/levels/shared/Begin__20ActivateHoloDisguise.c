/* Begin__20ActivateHoloDisguise -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the disguise animation on the player and starts the first state of the
 * disguise's own state machine.
 */

typedef struct Moby Moby;

typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    char pad_264[0xADC];
    StateMachine disguiseStates;            /* 0xD40 */
    State disguiseOn;                       /* 0xD54 */
} PLAYER;

typedef struct StateContext {
    char pad_00[0x10];
    PLAYER *player;                         /* 0x10 */
} StateContext;

typedef struct ActivateHoloDisguise {
    int unk_00;
    StateContext *context;                  /* 0x04 */
} ActivateHoloDisguise;

extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

void Begin__20ActivateHoloDisguise(ActivateHoloDisguise *self)
{
    PLAYER *player = self->context->player;

    MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0xA2, 0.0f);
    SetActiveState__12StateMachineP5State(&player->disguiseStates, &player->disguiseOn);
}
