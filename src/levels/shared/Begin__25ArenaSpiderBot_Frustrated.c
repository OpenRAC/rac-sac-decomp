struct MobyState {
    unsigned char reserved_0[0x48];
    unsigned int field_48;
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

extern void Begin__13ArenaPlayAnim(struct State *state);

void Begin__25ArenaSpiderBot_Frustrated(struct State *state)
{
    state->machine->actor->data->field_48 = 0;
    Begin__13ArenaPlayAnim(state);
}
