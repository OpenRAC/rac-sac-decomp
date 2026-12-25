/* GetDesiredState__16GadgetBotInWheel -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the wheel until a command asked the bot to leave it.
 */

typedef struct State State;

typedef struct StateMachine {
    char pad_00[4];
    State *active;                  /* 0x04 */
    char pad_08[4];
    struct WheelData *data;         /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
};

typedef struct WheelData {
    char pad_00[0x10];
    unsigned char leave;            /* 0x10 */
} WheelData;

typedef struct GadgetBotState {
    char pad_000[0x110];
    State exitWheel;                /* 0x110 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state;          /* 0x58 */
} Moby;

State *GetDesiredState__16GadgetBotInWheel(State *self)
{
    WheelData *data = self->machine->data;
    GadgetBotState *state = self->machine->moby->state;

    return data->leave ? &state->exitWheel : self;
}
