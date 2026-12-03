struct MobyState {
    unsigned char reserved_0[0xB8];
    unsigned int field_b8;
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

void Begin__15BoltThief_Laugh(struct State *state)
{
    state->machine->actor->data->field_b8 = 0;
    Begin__12PlayAnimTurn(state);
}
