/* GetDesiredState__18GadgetBotExitWheel -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands the choice of the next state to the state machine once the bot has
 * stepped out of the wheel; until then keeps this state.
 */

struct State;
struct Moby;

typedef struct StateMachine {
    int field_00;
    struct State *active;           /* 0x04 */
    char pad_08[4];
    void *data;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct ExitWheelData {
    float time;                     /* 0x00 */
} ExitWheelData;

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *machine);

State *GetDesiredState__18GadgetBotExitWheel(State *self)
{
    ExitWheelData *data = self->machine->data;

    if (data->time >= 1.0f)
        return GetDesiredStateDefault__12StateMachine(self->machine);
    return self;
}
