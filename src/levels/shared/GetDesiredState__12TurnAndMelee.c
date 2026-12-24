/* GetDesiredState__12TurnAndMelee -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in this state while the melee attack is running, otherwise returns the
 * machine's default state.
 */

struct State;

typedef struct {
    char pad_00[0x10];
    unsigned char attacking;        /* 0x10 */
} TurnAndMeleeData;

typedef struct {
    char pad_00[0xC];
    TurnAndMeleeData *data;         /* 0x0C */
} StateMachine;

typedef struct {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} TurnAndMelee;

extern struct State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

struct State *GetDesiredState__12TurnAndMelee(TurnAndMelee *self)
{
    StateMachine *machine = self->machine;

    if (machine->data->attacking == 1)
        return (struct State *)self;
    return GetDesiredStateDefault__12StateMachine(machine);
}
