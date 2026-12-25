/* CanActivate__16GadgetBotInWheel -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The bot can enter the wheel while its machine is in the wheel state at 0x198 and
 * that state is not this one.
 * The result is copied once more before it is returned.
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

typedef struct GadgetBotState {
    char pad_000[0x38];
    StateMachine machine;           /* 0x38 */
    char pad_04C[0x14C];
    State wheel;                    /* 0x198 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state;          /* 0x58 */
} Moby;

/* Conversion of a condition to a one-byte truth value. */
static __inline__ unsigned char ToBool(unsigned char value)
{
    return value;
}

int CanActivate__16GadgetBotInWheel(State *self)
{
    GadgetBotState *state = self->machine->moby->state;

    return ToBool(state->machine.active == &state->wheel && self->machine->active != self);
}
