struct StateMachine;
struct State;
struct Moby;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern void *MOBY_GetMobyAnim__FPC4Moby(const struct Moby *moby);
extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *machine);

struct EnterContext {
    unsigned char reserved[0x10];
    unsigned char enabled;
};

struct StateMachine {
    unsigned char reserved[0xC];
    const struct EnterContext *context;
    struct Moby *moby;
};

struct State {
    unsigned char reserved[4];
    struct StateMachine *machine;
};

struct State *GetDesiredState__7CPEnter(struct State *state)
{
    struct StateMachine *machine = state->machine;
    struct Moby *moby = machine->moby;

    if (machine->context->enabled != 0) {
        if ((MOBY_GetMobyAnim__FPC4Moby(moby) == (void *)0xF) &&
            MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            return GetDesiredStateDefault__12StateMachine(state->machine);
        }
        return state;
    }
    return state;
}
