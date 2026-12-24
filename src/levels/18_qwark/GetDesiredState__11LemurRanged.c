/* GetDesiredState__11LemurRanged -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the lemur's animation has finished, hands the choice of next state to the
 * state machine; otherwise keeps the current state.
 *
 * Adapted from rac-sac-decomp src/levels/10_carnival/GetDesiredState__30BasicGetHitWithGetDesiredState.c.
 */

struct State;
struct StateMachine;
struct Moby;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *machine);

struct State {
    unsigned char pad_00[4];        /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
};

struct StateMachine {
    unsigned char pad_00[0x10];     /* 0x00 */
    struct Moby *moby;              /* 0x10 */
};

struct State *GetDesiredState__11LemurRanged(struct State *self)
{
    if (!MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1))
        return self;
    return GetDesiredStateDefault__12StateMachine(self->machine);
}
