/* GetDesiredState__18AmoeboidSmall_Path -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the machine's default state when the flag at offset 0x64 of the
 * owner's sub-object is set; otherwise returns the context itself.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GetDesiredState__11ArenaGetHit.c.
 */

struct State;
struct StateMachine;

struct StateContext {
    unsigned char prefix[4];
    struct StateMachine *machine;
};

struct StateMachine {
    unsigned char pad_00[0x10];
    unsigned char *owner;
};

extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct State *GetDesiredState__18AmoeboidSmall_Path(const struct StateContext *self)
{
    struct StateMachine *machine = self->machine;
    unsigned char *sub = *(unsigned char **)(machine->owner + 0x58);

    if (sub[0x64] != 0)
        return GetDesiredStateDefault__12StateMachine(machine);
    return (struct State *)self;
}
