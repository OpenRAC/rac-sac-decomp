/* GadgetBot_GetWheelSpeed__FP4MobyPf -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether a bot is inside a wheel and stores the speed of that wheel. Only
 * the bot that the player controls has a speed, the others store 0.
 */

typedef struct State {
    char pad_00[0x4];
} State;

typedef struct StateMachine {
    int unk_00; /* 0x00 */
    State *active; /* 0x04 */
} StateMachine;

typedef struct GadgetBotState {
    char pad_000[0x24];
    StateMachine machine; /* 0x024 */
    char pad_02C[0xC];
    StateMachine playerMachine; /* 0x038 */
    char pad_040[0xC4];
    State stateInWheel; /* 0x104 */
    char pad_108[0x90];
    State statePlayerWheel; /* 0x198 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state; /* 0x58 */
} Moby;

typedef struct PlayerBot {
    Moby *moby;
} PlayerBot;

extern PlayerBot D_L04_00289A14;
extern float GetSpeed__9GBP_Wheel(State *wheel);

int GadgetBot_GetWheelSpeed__FP4MobyPf(Moby *self, float *speed)
{
    GadgetBotState *state = self->state;

    if (self != D_L04_00289A14.moby) {
        if (state->machine.active == &state->stateInWheel) {
            *speed = 0.0f;
            return 1;
        }
    } else {
        if (state->playerMachine.active == &state->statePlayerWheel) {
            *speed = GetSpeed__9GBP_Wheel(state->playerMachine.active);
            return 1;
        }
    }
    return 0;
}
