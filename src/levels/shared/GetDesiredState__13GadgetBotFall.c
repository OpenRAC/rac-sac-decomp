/* GetDesiredState__13GadgetBotFall -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the fallen bot plays its landing animation, sends the player's bot to its own
 * follow-up state and any other bot to the default choice; else keeps falling.
 */

typedef struct Moby {
    char pad_00[0x58];
    struct BotState *state;         /* 0x58 */
} Moby;

typedef struct State {
    char pad_00[4];
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *data;                     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct BotState {
    char pad_000[0x11C];
    State landed;                   /* 0x11C */
} BotState;

typedef struct PlayerBot {
    Moby *moby;
} PlayerBot;

extern PlayerBot D_L04_00289A14;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__13GadgetBotFall(State *self)
{
    Moby *moby = self->machine->moby;
    BotState *state = moby->state;

    if (moby == D_L04_00289A14.moby) {
        if (MOBY_GetMobyAnim__FPC4Moby(moby) == 11)
            return &state->landed;
    } else {
        if (MOBY_GetMobyAnim__FPC4Moby(moby) == 11)
            return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return self;
}
