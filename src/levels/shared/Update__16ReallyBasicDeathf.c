struct StateMachine;
struct State;
struct Moby;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

struct StateMachine {
    unsigned char reserved[0x10];
    struct Moby *moby;
};

struct State {
    unsigned char reserved[4];
    const struct StateMachine *machine;
};

void Update__16ReallyBasicDeathf(struct State *state, float elapsed)
{
    struct Moby *moby = state->machine->moby;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
