struct StateMachine;
struct State;
struct Moby;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
struct StateMachine {
    unsigned char reserved[0x10];
    struct Moby *moby;
};

struct State {
    unsigned char reserved[4];
    const struct StateMachine *machine;
    unsigned char reserved_08[4];
    int finished;
};

void Update__11PirateAlertf(struct State *state, float elapsed)
{
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(state->machine->moby, 1))
        state->finished = 1;
}
