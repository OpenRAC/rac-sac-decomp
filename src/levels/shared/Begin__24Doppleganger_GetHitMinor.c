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

extern void Begin__17ReallyBasicGetHit(struct State *state);

void Begin__24Doppleganger_GetHitMinor(struct State *state)
{
    state->machine->actor->data->field_3d = 1;
    Begin__17ReallyBasicGetHit(state);
}
