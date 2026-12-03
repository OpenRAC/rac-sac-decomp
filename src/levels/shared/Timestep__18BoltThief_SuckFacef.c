struct State;

struct MobyData {
    unsigned char reserved[0x54];
    int field_54;
};

struct Moby {
    unsigned char reserved[0x58];
    const struct MobyData *data;
};

struct StateMachine {
    unsigned char reserved[4];
    const struct State *active;
    unsigned char reserved_08[8];
    const struct Moby *moby;
};

struct BoltThief_SuckFace {
    unsigned char reserved[4];
    const struct StateMachine *machine;
    unsigned char reserved_08[8];
    float elapsed;
};

void Timestep__18BoltThief_SuckFacef(struct BoltThief_SuckFace *state, float elapsed)
{
    const struct StateMachine *machine = state->machine;
    const struct MobyData *data = machine->moby->data;

    if (data->field_54 == 0 && machine->active != (const struct State *)((const unsigned char *)data + 0x1D0))
        state->elapsed += elapsed;
}
