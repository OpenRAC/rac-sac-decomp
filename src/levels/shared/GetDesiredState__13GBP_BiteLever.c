/* GetDesiredState__13GBP_BiteLever -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the bite lever in its current state until its animation has
 * finished, then asks the state machine for the default next state.
 *
 * Adapted from rac-sac-decomp src/levels/27_qwarkdam/GetDesiredState__7CPEnter.c.
 */

struct Moby;
struct StateMachine;
struct State;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *machine);

struct BiteLeverContext {
    unsigned char pad00[0x1C];
    int mode;                   /* 0x1C */
};

struct StateMachine {
    unsigned char pad00[0xC];
    const struct BiteLeverContext *context; /* 0x0C */
    struct Moby *moby;                      /* 0x10 */
};

struct State {
    unsigned char pad00[4];
    struct StateMachine *machine;           /* 0x04 */
};

struct State *GetDesiredState__13GBP_BiteLever(struct State *state)
{
    struct StateMachine *machine = state->machine;
    struct Moby *moby = machine->moby;

    if (machine->context->mode == 3) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            return GetDesiredStateDefault__12StateMachine(state->machine);
        }
    }
    return state;
}
