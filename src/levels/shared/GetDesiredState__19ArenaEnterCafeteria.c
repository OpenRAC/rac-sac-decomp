/* GetDesiredState__19ArenaEnterCafeteria -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * State of the arena enemy entering the cafeteria: stays in this state until the
 * owner's flag at 0x1D is set, then moves on to the chosen next state, or to
 * the default state of the machine when none was chosen.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GetDesiredState__11ArenaPorked.c.
 */

struct State;

typedef struct StateOwner {
    char pad_00[0x1D];
    unsigned char unk_1D;           /* 0x1D */
} StateOwner;

typedef struct StateMachine {
    char pad_00[0xC];
    StateOwner *owner;              /* 0x0C */
} StateMachine;

typedef struct ArenaEnterCafeteria {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x20];
    struct State *nextState;        /* 0x28 */
} ArenaEnterCafeteria;

extern struct State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

struct State *GetDesiredState__19ArenaEnterCafeteria(ArenaEnterCafeteria *self)
{
    StateMachine *machine = self->machine;

    if (machine->owner->unk_1D != 0) {
        if (self->nextState != 0)
            return self->nextState;
        return GetDesiredStateDefault__12StateMachine(machine);
    }
    return (struct State *)self;
}
