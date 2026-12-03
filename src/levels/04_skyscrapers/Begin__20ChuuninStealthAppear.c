struct Moby {
    unsigned char reserved[0x64];
    unsigned int flags;
};

struct StateMachine {
    unsigned char reserved[0x10];
    struct Moby *actor;
};

struct State {
    unsigned char reserved[4];
    const struct StateMachine *machine;
};

extern void Begin__18BasicActivatedIdle(struct State *state);

void Begin__20ChuuninStealthAppear(struct State *state)
{
    struct Moby *moby = state->machine->actor;

    moby->flags |= 0x20;
    Begin__18BasicActivatedIdle(state);
}
