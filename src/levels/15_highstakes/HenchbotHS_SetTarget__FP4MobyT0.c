/* HenchbotHS_SetTarget__FP4MobyT0 -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the henchbot a new target and sends it there; without a target the henchbot
 * stays where it is and goes back to its first state.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct Navigate Navigate;

typedef struct State {
    char pad_00[4];
} State;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct HenchbotState {
    char pad_00[0x54];
    Moby *target;                   /* 0x54 */
    char pad_58[0x10];
    StateMachine machine;           /* 0x68 */
    State firstState;               /* 0x7C */
} HenchbotState;

struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x18];
    Navigate *navigate;             /* 0x54 */
    HenchbotState *state;           /* 0x58 */
};

extern void Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

void HenchbotHS_SetTarget__FP4MobyT0(Moby *self, Moby *target)
{
    HenchbotState *state = self->state;
    Navigate *navigate = self->navigate;

    state->target = target;
    if (target == 0) {
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &self->position, 1);
        SetActiveState__12StateMachineP5State(&state->machine, &state->firstState);
    } else {
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &target->position, 1);
    }
}
