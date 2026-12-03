struct MobyState {
    unsigned char reserved_0[0xF6];
    unsigned char field_f6;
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

extern void Begin__12PlayAnimTurn(struct State *state);

void Begin__9Drone_Arm(struct State *state)
{
    state->machine->actor->data->field_f6 = 1;
    Begin__12PlayAnimTurn(state);
}
