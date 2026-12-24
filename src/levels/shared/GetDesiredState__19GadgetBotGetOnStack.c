/* GetDesiredState__19GadgetBotGetOnStack -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in this state while the stack is being built, goes on to the next one
 * once it stands, and otherwise leaves the choice to the state machine.
 */

typedef struct State {
    char pad_00[4];
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct GadgetBotData {
    char pad_00[0x154];
    State stacked;                  /* 0x154 */
} GadgetBotData;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotData *state;           /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

extern unsigned char D_L04_003D26D1;
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__19GadgetBotGetOnStack(State *self)
{
    GadgetBotData *data = self->machine->moby->state;

    if (D_L04_003D26D1 == 1)
        return self;
    if (D_L04_003D26D1 == 2)
        return &data->stacked;
    return GetDesiredStateDefault__12StateMachine(self->machine);
}
