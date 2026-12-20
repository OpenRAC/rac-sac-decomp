/* GetDesiredState__16GadgetBotShocked -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the owning moby's animation has finished, hands the choice of next state
 * to the state machine; otherwise keeps the current state.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/GetDesiredState__9Drone_Arm.c.
 */

struct State;
struct StateMachine;
struct Moby;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *machine);

struct State {
    char pad_00[4];                 /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
};

struct StateMachine {
    char pad_00[0x10];              /* 0x00 */
    struct Moby *moby;              /* 0x10 */
};

struct State *GetDesiredState__16GadgetBotShocked(struct State *self)
{
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1))
        return GetDesiredStateDefault__12StateMachine(self->machine);
    return self;
}
