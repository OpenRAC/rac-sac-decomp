/* GetDesiredState__20Doppleganger_Respawn -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the machine's default state when the owner's type is 2; otherwise
 * returns the context itself.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GetDesiredState__11ArenaGetHit.c.
 */

struct State;
struct StateMachine;

struct StateContext {
    unsigned char prefix[4];
    struct StateMachine *machine;       /* 0x04 */
};

struct StateOwner {
    unsigned char pad_00[0x14];
    int type;                           /* 0x14 */
};

struct StateMachine {
    unsigned char pad_00[0xC];
    struct StateOwner *owner;           /* 0x0C */
};

extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct State *GetDesiredState__20Doppleganger_Respawn(const struct StateContext *self)
{
    struct StateMachine *machine = self->machine;
    struct State *state;

    state = (machine->owner->type == 2) ? GetDesiredStateDefault__12StateMachine(machine) : (struct State *)self;
    return state;
}
