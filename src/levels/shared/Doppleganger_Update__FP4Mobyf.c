/* Doppleganger_Update__FP4Mobyf -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the state machine of the doppleganger, refreshes its collision while its lowest
 * flag is set and neither of two states is current, and passes its hidden mesh groups on to the drawn object.
 */

typedef struct State {
    char pad_00[0x4];
} State;

typedef struct StateMachine {
    State *first; /* 0x00 */
    State *current; /* 0x04 */
} StateMachine;

typedef struct ApeObj {
    char pad_00[0x118];
    unsigned int hiddenGroups; /* 0x118 */
} ApeObj;

typedef struct DopplegangerState {
    char pad_00[0xDC];
    StateMachine machine; /* 0xDC */
    char pad_E4[0x13C];
    State state_220;
    char pad_224[0xC];
    State state_230;
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x4C];
    ApeObj *object; /* 0x4C */
    char pad_50[0x8];
    DopplegangerState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags; /* 0x74 */
} Moby;

extern void Update__12StateMachinef(StateMachine *machine, float dt);
extern void Doppleganger_Moved__FP4Moby(Moby *moby);

void Doppleganger_Update__FP4Mobyf(Moby *self, float dt)
{
    DopplegangerState *state = self->state;
    StateMachine *machine = &state->machine;

    Update__12StateMachinef(machine, dt);
    if ((self->flags & 1) && machine->current != &state->state_220 && machine->current != &state->state_230) {
        Doppleganger_Moved__FP4Moby(self);
    }
    if (self->object != 0) {
        self->object->hiddenGroups = ~self->drawFlags;
    }
}
