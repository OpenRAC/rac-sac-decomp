/* GetDesiredState__24BoltThief_FallIntoCombat -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the machine's default state when the owner's flag at offset 0x9 is
 * set; otherwise returns the context itself.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/GetDesiredState__12WaitressIdle.c.
 */

struct State;
struct StateMachine;

struct StateContext {
    unsigned char prefix[4];
    struct StateMachine *machine;
};

struct StateMachine {
    unsigned char pad_00[0xC];
    unsigned char *owner;
};

extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct State *GetDesiredState__24BoltThief_FallIntoCombat(const struct StateContext *self)
{
    struct StateMachine *machine = self->machine;

    if (machine->owner[0x9] != 0)
        return GetDesiredStateDefault__12StateMachine(machine);
    return (struct State *)self;
}
