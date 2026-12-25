/* Kingpin_CheckIfMissionComplete__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the kingpin is in the idle state that ends his path, with no
 * guard left.
 * If a guard still lives, the mission fails instead.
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
    char pad_F0[0x10];
    State idle;                     /* 0x100 */
    char pad_10C[0x34];
    CapturedClankState capturedClank;   /* 0x140 */
} KingpinVars;

typedef struct Moby {
    char pad_00[0x58];
    KingpinVars *vars;              /* 0x58 */
} Moby;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int Kingpin_GetLivingGuardCount__FP4Moby(Moby *self);
extern int GetIdleType__17KingpinState_Idle(State *self);

static __inline__ void SetCaptureType(CapturedClankState *state, int type)
{
    state->captureType = type;
}

static __inline__ void CaptureClank(KingpinVars *vars, int type)
{
    CapturedClankState *state = &vars->capturedClank;

    SetCaptureType(state, type);
    SetActiveState__12StateMachineP5State(&vars->machine, (State *)state);
}

int Kingpin_CheckIfMissionComplete__FP4Moby(Moby *self)
{
    KingpinVars *vars = self->vars;

    if (Kingpin_GetLivingGuardCount__FP4Moby(self) != 0) {
        CaptureClank(vars, 2);
        return 0;
    }
    if (!(vars->machine.current == &vars->idle && GetIdleType__17KingpinState_Idle(vars->machine.current) == 1))
        return 0;
    return 1;
}
