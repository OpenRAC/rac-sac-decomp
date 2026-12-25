/* GadgetBot_IsPlayerInWheel__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the wheel the player bot is in while its wheel state is the current
 * one, else 0.
 */

typedef struct State {
    int unk_00;                     /* 0x00 */
} State;

struct Moby;

typedef struct WheelData {
    char pad_00[0x24];
    struct Moby *wheel;             /* 0x24 */
} WheelData;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    WheelData *data;                /* 0x0C */
} StateMachine;

typedef struct BotState {
    char pad_00[0x38];
    StateMachine machine;           /* 0x038 */
    char pad_48[0x150];
    State wheel;                    /* 0x198 */
} BotState;

typedef struct Moby {
    char pad_00[0x58];
    BotState *state;                /* 0x58 */
} Moby;

typedef struct PlayerBot {
    Moby *moby;                     /* 0x00 */
} PlayerBot;

extern PlayerBot D_L04_00289A14;

static __inline__ int IsCurrent(StateMachine *machine, State *state)
{
    return machine->current == state;
}

Moby *GadgetBot_IsPlayerInWheel__Fv(void)
{
    BotState *bot = D_L04_00289A14.moby->state;
    StateMachine *machine = &bot->machine;

    if (IsCurrent(machine, &bot->wheel))
        return machine->data->wheel;
    return 0;
}
