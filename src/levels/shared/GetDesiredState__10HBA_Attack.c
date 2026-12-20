/* GetDesiredState__10HBA_Attack -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the next state for the attack controller: when its owner's sub-object
 * has a non-null pointer at offset 0x11C the melee state logic is used,
 * otherwise the machine's default state is returned.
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

extern struct State *GetDesiredState__10BasicMelee(const struct StateContext *self);
extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct State *GetDesiredState__10HBA_Attack(const struct StateContext *self)
{
    struct StateMachine *machine = self->machine;
    unsigned char *sub = *(unsigned char **)(machine->owner + 0x58);

    if (*(void **)(sub + 0x11C) == 0) {
        return GetDesiredStateDefault__12StateMachine(machine);
    }
    return GetDesiredState__10BasicMelee(self);
}
