/* GetDesiredState__13EnemyTakeDown -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the default follow-up state when the context is enabled and the
 * moby animation is done, otherwise returns the state itself.
 *
 * Adapted from rac-sac-decomp src/levels/27_qwarkdam/GetDesiredState__7CPEnter.c.
 */

struct StateMachine;
struct State;
struct Moby;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *machine);

struct TakeDownContext {
    unsigned char reserved[0x74];
    unsigned char enabled;
};

struct StateMachine {
    unsigned char reserved[0xC];
    const struct TakeDownContext *context;
    struct Moby *moby;
};

struct State {
    unsigned char reserved[4];
    struct StateMachine *machine;
};

struct State *GetDesiredState__13EnemyTakeDown(struct State *state)
{
    struct StateMachine *machine = state->machine;
    struct Moby *moby = machine->moby;

    if (machine->context->enabled != 0) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            return GetDesiredStateDefault__12StateMachine(state->machine);
        }
        return state;
    }
    return state;
}
