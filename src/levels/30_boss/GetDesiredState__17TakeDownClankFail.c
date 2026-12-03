struct StateMachine;
struct State;
struct Moby;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);

struct Moby {
    unsigned char reserved[0x58];
    unsigned char *behavior;
};

struct State {
    unsigned char reserved[4];
    const struct StateMachine *machine;
};

struct StateMachine {
    unsigned char reserved[0x10];
    struct Moby *moby;
};

struct State *GetDesiredState__17TakeDownClankFail(struct State *state)
{
    struct Moby *moby = state->machine->moby;

    if (!MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        return state;
    return (struct State *)(moby->behavior + 0x14);
}
