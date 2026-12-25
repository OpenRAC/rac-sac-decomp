/* Kingpin_GuardFoundClank__FP4Mobyb -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the kingpin in the state of having caught Clank when a guard finds him,
 * unless he is in it already.
 */

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct CapturedClankState {
    char pad_00[0xC];
    unsigned char captureType;      /* 0x0C */
} CapturedClankState;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

typedef struct KingpinVars {
    char pad_00[0xE8];
    StateMachine machine;           /* 0xE8 */
    char pad_F0[0x50];
    CapturedClankState capturedClank;   /* 0x140 */
} KingpinVars;

typedef struct Moby {
    char pad_00[0x58];
    KingpinVars *vars;              /* 0x58 */
} Moby;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ void SetCaptureType(CapturedClankState *state, int type)
{
    state->captureType = type;
}

void Kingpin_GuardFoundClank__FP4Mobyb(Moby *self, int seen)
{
    KingpinVars *vars = self->vars;
    StateMachine *machine = &vars->machine;
    CapturedClankState *captured = &vars->capturedClank;

    if (machine->current != (State *)captured) {
        SetCaptureType(captured, seen ? 5 : 4);
        SetActiveState__12StateMachineP5State(machine, (State *)captured);
    }
}
