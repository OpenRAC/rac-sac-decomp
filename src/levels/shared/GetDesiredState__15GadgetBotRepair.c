/* GetDesiredState__15GadgetBotRepair -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the machine's default state when the flag word at offset 0x204 of the
 * owner's sub-object is clear; otherwise returns the context itself.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/GetDesiredState__13Amoeboid_Path.c.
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

struct State *GetDesiredState__15GadgetBotRepair(const struct StateContext *self)
{
    struct StateMachine *machine = self->machine;
    unsigned char *sub = *(unsigned char **)(machine->owner + 0x58);

    return *(int *)(sub + 0x204) != 0 ? (struct State *)self
                                      : GetDesiredStateDefault__12StateMachine(machine);
}
