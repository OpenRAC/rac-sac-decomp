/* HenchbotGondola_GetDesiredState__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the next state of a gondola henchbot: jumps after the player to another gondola,
 * attacks or chases him on its own gondola, or idles.
 */

typedef struct Moby Moby;

typedef struct State {
    void *vtable;
    struct StateMachine *machine;
    int unk_08;
} State;

typedef struct StateMachine {
    char pad_00[0x30];
} StateMachine;

typedef struct HenchbotState {
    char pad_000[0x20];
    Moby *controller;               /* 0x020 */
    char pad_024[8];
    StateMachine machine;           /* 0x02C */
    char pad_05C[0x38];
    Moby *gondola;                  /* 0x094 */
    char pad_098[0x60];
    State idle;                     /* 0x0F8 */
    State goToTarget;               /* 0x104 */
    char pad_110[0x44];
    State chargeAttack;             /* 0x154 */
    State bite;                     /* 0x160 */
    char pad_16C[0x24];
    State gondolaJump;              /* 0x190 */
} HenchbotState;

struct Moby {
    char pad_00[0x58];
    HenchbotState *state;           /* 0x58 */
};

extern Moby *Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(Moby *controller);
extern int CanActivate__27HenchbotGondola_GondolaJump(State *self);
extern int CanActivate__28HenchbotGondola_ChargeAttack(State *self);
extern int CanActivate__20HenchbotGondola_Bite(State *self);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void StartJump__27HenchbotGondola_GondolaJump15GondolaJumpTypeb(State *self, int type, int wait);

State *HenchbotGondola_GetDesiredState__FP4Moby(Moby *moby)
{
    HenchbotState *state = moby->state;
    StateMachine *machine = &state->machine;
    Moby *playerGondola = Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(state->controller);

    if (CanActivate__27HenchbotGondola_GondolaJump(&state->gondolaJump)) {
        SetActiveState__12StateMachineP5State(machine, &state->gondolaJump);
        StartJump__27HenchbotGondola_GondolaJump15GondolaJumpTypeb(&state->gondolaJump, 1, 1);
        return &state->gondolaJump;
    }
    if (state->gondola == playerGondola) {
        if (CanActivate__28HenchbotGondola_ChargeAttack(&state->chargeAttack)) {
            return &state->chargeAttack;
        }
        if (CanActivate__20HenchbotGondola_Bite(&state->bite)) {
            return &state->bite;
        }
        return &state->goToTarget;
    }
    return &state->idle;
}
