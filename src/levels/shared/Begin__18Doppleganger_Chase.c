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

extern void Begin__10BasicChase(struct State *state);

void Begin__18Doppleganger_Chase(struct State *state)
{
    state->machine->actor->data->field_9c = 1;
    Begin__10BasicChase(state);
}
