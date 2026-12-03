struct State;

struct ActorData {
    unsigned char reserved_00[0x24];
    const struct State *active;
    unsigned char reserved_28[0xE4];
    unsigned char inline_state;
};

struct Moby {
    unsigned char reserved[0x58];
    const struct ActorData *data;
};

int RobotNinja_IsInDefendState__FP4Moby(const struct Moby *moby)
{
    const struct ActorData *data = moby->data;

    return data->active == (const struct State *)&data->inline_state;
}
