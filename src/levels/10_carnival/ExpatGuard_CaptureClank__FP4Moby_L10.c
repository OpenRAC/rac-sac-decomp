/* ExpatGuard_CaptureClank__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the guard to its capture state, or leaves the capture pending while one
 * of the states that cannot be interrupted is active.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    VEC4 right;           /* 0x00 */
    VEC4 forward;         /* 0x10 */
    VEC4 up;              /* 0x20 */
    VEC3 pos;             /* 0x30 */
    float pos_w;          /* 0x3C */
    void *type;           /* 0x40 */
    unsigned char form;   /* 0x44 */
    unsigned char mode;   /* 0x45 */
    char pad_46[0xE];
    void *params;         /* 0x54 */
    void *state;          /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;   /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct State {
    int unk_00;
    int unk_04;
    const void *vtbl;         /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;             /* 0x00 */
    State *current;           /* 0x04 */
} StateMachine;

typedef struct {
    char pad_00[0x28];
    StateMachine machine;     /* 0x28 */
    char pad_30[0x70];
    unsigned char capturePending; /* 0xA0 */
    char pad_A1[0xA7];
    State state_148;          /* 0x148 */
    char pad_154[0xC];
    State state_160;          /* 0x160 */
    char pad_16C[0xC];
    State state_178;          /* 0x178 */
    char pad_184[0x30];
    State state_1B4;          /* 0x1B4 */
    State captureState;       /* 0x1C0 */
    char pad_1CC[0x74];
    State state_240;          /* 0x240 */
} GuardState;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

void ExpatGuard_CaptureClank__FP4Moby(Moby *self)
{
    GuardState *state = (GuardState *)self->state;
    StateMachine *machine = &state->machine;

    if (machine->current == &state->state_148 || machine->current == &state->state_160
        || machine->current == &state->state_178 || machine->current == &state->state_1B4
        || machine->current == &state->state_240) {
        state->capturePending = 1;
    } else {
        state->capturePending = 0;
        SetActiveState__12StateMachineP5State(machine, &state->captureState);
    }
}
