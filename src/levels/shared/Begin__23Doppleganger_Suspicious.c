struct MobyState {
    unsigned char reserved_0[0x9C];
    unsigned char field_9c;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyState *data;
};

struct StateMachine {
    unsigned char reserved_0[0x10];
    struct Moby *actor;
};

struct State {
    unsigned char reserved_0[0x4];
    struct StateMachine *machine;
};

extern void ChangeSubstate__23Doppleganger_SuspiciousUi(struct State *state, unsigned int substate);

void Begin__23Doppleganger_Suspicious(struct State *state)
{
    state->machine->actor->data->field_9c = 1;
    ChangeSubstate__23Doppleganger_SuspiciousUi(state, 0);
}
