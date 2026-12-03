struct MobyState {
    unsigned char reserved_0[0x3D];
    unsigned char field_3d;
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

void Begin__23Doppleganger_GoDisguise(struct State *state)
{
    state->machine->actor->data->field_3d = 0;
    Begin__12PlayAnimTurn(state);
}
