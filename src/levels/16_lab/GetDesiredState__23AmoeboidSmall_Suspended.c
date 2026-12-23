/* GetDesiredState__23AmoeboidSmall_Suspended -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the machine's default state once the owner's mode equals 4;
 * otherwise stays in the current state.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GetDesiredState__28AmoeboidSmall_LaunchFromTube.c.
 */

struct State;
struct StateMachine;

struct StateContext {
    char pad_00[4];
    struct StateMachine *machine;   /* 0x04 */
};

struct StateOwner {
    char pad_00[4];
    unsigned char mode;             /* 0x04 */
};

struct StateMachine {
    char pad_00[0x0C];
    struct StateOwner *owner;       /* 0x0C */
};

extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct State *GetDesiredState__23AmoeboidSmall_Suspended(const struct StateContext *self)
{
    struct StateMachine *machine = self->machine;

    if (machine->owner->mode == 4)
        return GetDesiredStateDefault__12StateMachine(machine);
    return (struct State *)self;
}
