struct StateMachine;
struct State;
struct Moby;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern void *MOBY_GetMobyAnim__FPC4Moby(const struct Moby *moby);
extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *machine);
struct StateMachine {
    unsigned char reserved[0x10];
    struct Moby *moby;
};

struct Moby {
    unsigned char reserved[0x76];
    unsigned char field_76;
};

struct State {
    unsigned char reserved[4];
    struct StateMachine *machine;
};

struct State *GetDesiredState__13HBA_EnterJump(struct State *state)
{
    struct Moby *moby = state->machine->moby;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == (void *)7) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            moby->field_76 = 0xF;
            return GetDesiredStateDefault__12StateMachine(state->machine);
        }
        return state;
    }
    return state;
}
