/* Waitress_Update__FP4Mobyf -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the waitress into her alerted state when she notices a change, unless
 * she is already in it or in the state after it, then runs her state machine.
 */

typedef struct State {
    char pad_00[0x14];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    char pad_08[0xC];
} StateMachine;

typedef struct WaitressState {
    char pad_00[0x78];
    StateMachine machine;           /* 0x78 */
    char pad_8C[0x58];
    State alerted;                  /* 0xE4 */
    State field_F8;                 /* 0xF8 */
} WaitressState;

typedef struct Moby {
    char pad_00[0x58];
    WaitressState *state;           /* 0x58 */
} Moby;

extern int Waitress_DetectChange__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern void Update__12StateMachinef(StateMachine *self, float dt);

static __inline__ State *GetActiveState(StateMachine *self)
{
    return self->current;
}

void Waitress_Update__FP4Mobyf(Moby *moby, float dt)
{
    WaitressState *state = moby->state;

    if (GetActiveState(&state->machine) != &state->field_F8 &&
        GetActiveState(&state->machine) != &state->alerted &&
        Waitress_DetectChange__FP4Moby(moby))
        SetActiveState__12StateMachineP5State(&state->machine, &state->alerted);
    Update__12StateMachinef(&state->machine, dt);
}
