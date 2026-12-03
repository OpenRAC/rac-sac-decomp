struct State;

struct GadgetBotData {
    unsigned char reserved_00[0x28];
    const struct State *state_28;
    unsigned char reserved_2c[0x10];
    const struct State *state_3c;
    unsigned char reserved_40[0x1DC];
    unsigned int flags;
    unsigned char reserved_220[0xC];
    int mode;
};

struct Moby {
    unsigned char reserved[0x58];
    const struct GadgetBotData *data;
};

struct StateMachine {
    unsigned char reserved[0x10];
    const struct Moby *actor;
};

struct State {
    unsigned char reserved[4];
    const struct StateMachine *machine;
};

int CanActivate__16GadgetBotShocked(const struct State *state)
{
    const struct GadgetBotData *data = state->machine->actor->data;
    int can_activate = 0;

    if (data->state_28 != state && data->state_3c != state && data->mode == 1)
        can_activate = data->flags & 1;
    return can_activate;
}
