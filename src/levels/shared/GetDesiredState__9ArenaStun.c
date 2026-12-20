/* GetDesiredState__9ArenaStun -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the machine's default state when the counter behind the machine
 * is not positive; otherwise returns the context itself.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GetDesiredState__11ArenaGetHit.c.
 */

struct State;
struct StateMachine;

struct StateContext {
    unsigned char prefix[4];
    struct StateMachine *machine;       /* 0x04 */
};

struct StateCounter {
    int value;                          /* 0x00 */
};

struct StateMachine {
    unsigned char pad_00[0xC];
    struct StateCounter *counter;       /* 0x0C */
};

extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct State *GetDesiredState__9ArenaStun(const struct StateContext *self)
{
    struct StateMachine *machine = self->machine;

    if (machine->counter->value <= 0)
        return GetDesiredStateDefault__12StateMachine(machine);
    return (struct State *)self;
}
