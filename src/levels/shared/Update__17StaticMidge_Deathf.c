struct StateMachine;
struct State;
struct Moby;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);

extern void StaticMidge_Destroy__FP4Moby(struct Moby *moby);

struct StateMachine {
    unsigned char reserved[0x10];
    struct Moby *moby;
};

struct State {
    unsigned char reserved[4];
    const struct StateMachine *machine;
};

void Update__17StaticMidge_Deathf(struct State *state, float elapsed)
{
    struct Moby *moby = state->machine->moby;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        StaticMidge_Destroy__FP4Moby(moby);
}
