struct MobyState {
    unsigned char reserved_0[0x3F0];
    unsigned char field_3f0;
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

extern void Begin__20BasicChaseControlled(struct State *state);

void Begin__22StaticMidge_AlertChase(struct State *state)
{
    state->machine->actor->data->field_3f0 = 1;
    Begin__20BasicChaseControlled(state);
}
