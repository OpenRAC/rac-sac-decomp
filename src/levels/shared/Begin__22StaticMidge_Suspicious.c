struct MobyState {
    unsigned char reserved[0x3F0];
    unsigned char flag;
};

struct Moby {
    unsigned char reserved[0x58];
    struct MobyState *data;
};

struct StateMachine {
    unsigned char reserved[0x10];
    struct Moby *actor;
};

struct State {
    unsigned char reserved[4];
    const struct StateMachine *machine;
};

extern void Begin__15AlertSuspicious(struct State *state);

void Begin__22StaticMidge_Suspicious(struct State *state)
{
    state->machine->actor->data->flag = 1;
    Begin__15AlertSuspicious(state);
}
