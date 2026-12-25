/* GetDesiredState__19GadgetBotAggressive -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Goes to the bot's state at offset 0x58 when the machine's data asks for it with
 * the value 3, otherwise to the machine's default state.
 */

typedef struct State State;

typedef struct GadgetBotContent {
    char pad_00[0x58];
    char state_58[4];               /* 0x58 */
} GadgetBotContent;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotContent *content;      /* 0x58 */
} Moby;

typedef struct StateData {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
} StateData;

typedef struct StateMachine {
    char pad_00[0xC];
    StateData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotAggressive {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} GadgetBotAggressive;

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__19GadgetBotAggressive(GadgetBotAggressive *self)
{
    StateMachine *machine = self->machine;
    StateData *data = machine->data;
    GadgetBotContent *content = machine->moby->content;

    if (data->unk_04 != 3)
        return GetDesiredStateDefault__12StateMachine(machine);
    return (State *)content->state_58;
}
