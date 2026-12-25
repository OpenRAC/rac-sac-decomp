/* GetDesiredState__16GadgetBotOnStack -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays on the stack while the player is on it, otherwise asks for the state at 0x6C.
 */

typedef struct State State;

typedef struct StateMachine {
    char pad_00[4];
    State *active;                  /* 0x04 */
    char pad_08[4];
    struct OnStackData *data;         /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
};

typedef struct GadgetBotState {
    char pad_000[0x6C];
    State follow;                   /* 0x6C */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state;          /* 0x58 */
} Moby;

extern unsigned char D_L04_003D26D1;

State *GetDesiredState__16GadgetBotOnStack(State *self)
{
    GadgetBotState *state = self->machine->moby->state;

    if (!D_L04_003D26D1)
        return &state->follow;
    return self;
}
