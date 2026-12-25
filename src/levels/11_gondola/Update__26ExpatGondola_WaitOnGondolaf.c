/* Update__26ExpatGondola_WaitOnGondolaf -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the idle animation going and starts the jump when the combat controller says it
 * is time.
 */

struct Moby;

typedef struct State {
    char pad_00[0x10];
} State;

typedef struct ExpatData {
    char pad_00[0x20];
    struct Moby *controller;        /* 0x20 */
    char pad_24[0x18C];
    State jumpState;                /* 0x1B0 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x58];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_WaitOnGondola {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGondola_WaitOnGondola;

extern void ExpatShared_UpdateIdleAnim__FP4Mobyf(Moby *moby, float blend);
extern int Lvl04GondalaCombatCtrl_CheckIfTimeToJump__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

void Update__26ExpatGondola_WaitOnGondolaf(ExpatGondola_WaitOnGondola *self, float dt)
{
    Moby *moby = self->machine->moby;
    ExpatData *data = moby->data;

    ExpatShared_UpdateIdleAnim__FP4Mobyf(moby, 0.12f);
    if (Lvl04GondalaCombatCtrl_CheckIfTimeToJump__FP4Moby(data->controller))
        SetActiveState__12StateMachineP5State(self->machine, &data->jumpState);
}
