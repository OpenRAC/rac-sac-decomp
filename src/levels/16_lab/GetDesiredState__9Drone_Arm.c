struct StateMachine;
struct State;
struct Moby;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);

struct State {
    unsigned char reserved[4];
    const struct StateMachine *machine;
    unsigned char reserved_08[8];
    struct State *next;
};

struct StateMachine {
    unsigned char reserved[0x10];
    struct Moby *moby;
};

struct State *GetDesiredState__9Drone_Arm(struct State *state)
{
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(state->machine->moby, 1))
        return state->next;
    return state;
}
