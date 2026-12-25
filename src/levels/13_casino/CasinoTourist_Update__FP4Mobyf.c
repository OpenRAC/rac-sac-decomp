/* CasinoTourist_Update__FP4Mobyf -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the tourist's timer down, switches to the surprised state when the
 * player is seen changing, and runs the state machine.
 */

typedef struct State {
    int unk_00;                             /* 0x00 */
} State;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
} StateMachine;

typedef struct CasinoTouristContent {
    char pad_00[0x60];
    StateMachine machine;                   /* 0x060 */
    char pad_68[0x8C];
    State surprise;                         /* 0x0F4 */
    char pad_F8[0x14];
    State hysteric;                         /* 0x10C */
} CasinoTouristContent;

typedef struct Moby {
    char pad_00[0x58];
    CasinoTouristContent *content;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

extern int CasinoTourist_DetectChange__FP4Moby(Moby *self);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern void Update__12StateMachinef(StateMachine *self, float dt);

static __inline__ int IsInState(const StateMachine *machine, const State *state)
{
    return machine->current == state;
}

void CasinoTourist_Update__FP4Mobyf(Moby *self, float dt)
{
    CasinoTouristContent *content = self->content;

    if (self->timer > 0.0f)
        self->timer -= dt;
    if (!IsInState(&content->machine, &content->hysteric) && !IsInState(&content->machine, &content->surprise)) {
        if (CasinoTourist_DetectChange__FP4Moby(self))
            SetActiveState__12StateMachineP5State(&content->machine, &content->surprise);
    }
    Update__12StateMachinef(&content->machine, dt);
}
