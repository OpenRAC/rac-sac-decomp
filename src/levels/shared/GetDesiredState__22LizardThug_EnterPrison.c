/* GetDesiredState__22LizardThug_EnterPrison -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * State of the lizard thug entering the prison: stays in this state until the
 * owner's flag at 0x05 is set, then moves on to the chosen next state, or to
 * the default state of the machine when none was chosen.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GetDesiredState__11ArenaPorked.c.
 */

struct State;

typedef struct StateOwner {
    char pad_00[0x05];
    unsigned char unk_05;           /* 0x05 */
} StateOwner;

typedef struct StateMachine {
    char pad_00[0xC];
    StateOwner *owner;              /* 0x0C */
} StateMachine;

typedef struct LizardThug_EnterPrison {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x20];
    struct State *nextState;        /* 0x28 */
} LizardThug_EnterPrison;

extern struct State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

struct State *GetDesiredState__22LizardThug_EnterPrison(LizardThug_EnterPrison *self)
{
    StateMachine *machine = self->machine;

    if (machine->owner->unk_05 != 0) {
        if (self->nextState != 0)
            return self->nextState;
        return GetDesiredStateDefault__12StateMachine(machine);
    }
    return (struct State *)self;
}
