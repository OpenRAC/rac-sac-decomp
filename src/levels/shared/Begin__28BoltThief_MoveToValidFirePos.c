struct MobyState {
    unsigned char reserved_0[0xC8];
    unsigned char field_c8;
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

extern void Begin__21MoveToValidFirePosLOS(struct State *state);

void Begin__28BoltThief_MoveToValidFirePos(struct State *state)
{
    state->machine->actor->data->field_c8 = 1;
    Begin__21MoveToValidFirePosLOS(state);
}
