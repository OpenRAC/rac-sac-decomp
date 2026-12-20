/* GetDesiredState__28AmoeboidSmall_LaunchFromTube -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the machine's default state when the type field of the owner's
 * sub-object equals 2; otherwise returns the context itself.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/GetDesiredState__11Drone_Intro.c.
 */

struct State;
struct StateMachine;

struct StateContext {
    unsigned char prefix[4];
    struct StateMachine *machine;   /* 0x04 */
};

struct StateOwner {
    unsigned char pad_00[0x0C];
    int type;                       /* 0x0C */
};

struct StateMachine {
    unsigned char pad_00[0x0C];
    struct StateOwner *owner;       /* 0x0C */
};

extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct State *GetDesiredState__28AmoeboidSmall_LaunchFromTube(const struct StateContext *self)
{
    struct StateMachine *machine = self->machine;

    if (machine->owner->type == 2)
        return GetDesiredStateDefault__12StateMachine(machine);
    return (struct State *)self;
}
