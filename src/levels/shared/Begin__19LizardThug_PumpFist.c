struct MobyState {
    unsigned char reserved_0[0x9C];
    unsigned int field_9c;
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

void Begin__19LizardThug_PumpFist(struct State *state)
{
    state->machine->actor->data->field_9c = 0;
    Begin__13ArenaPlayAnim(state);
}
