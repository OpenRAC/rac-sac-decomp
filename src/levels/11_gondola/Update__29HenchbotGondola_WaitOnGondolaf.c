/* Update__29HenchbotGondola_WaitOnGondolaf -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays one of two idle animations at random while the henchbot waits on its gondola,
 * and starts its gondola jump when the combat controller says so.
 */

typedef struct Moby Moby;

typedef struct HenchbotGondola_GondolaJump {
    char pad_00[4];
} HenchbotGondola_GondolaJump;

typedef struct HenchbotState {
    char pad_00[0x20];
    Moby *controller;               /* 0x20 */
    char pad_24[0x16C];
    HenchbotGondola_GondolaJump jump;   /* 0x190 */
} HenchbotState;

struct Moby {
    char pad_00[0x58];
    HenchbotState *state;           /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_WaitOnGondola {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} HenchbotGondola_WaitOnGondola;

extern int rand(void);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern int Lvl04GondalaCombatCtrl_CheckIfTimeToJump__FP4Moby(Moby *controller);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine,
                                                  HenchbotGondola_GondolaJump *state);
extern void StartJump__27HenchbotGondola_GondolaJump15GondolaJumpTypeb(
    HenchbotGondola_GondolaJump *self, int type, int b);

static __inline__ int RandomBelow(int count)
{
    return rand() % count;
}

void Update__29HenchbotGondola_WaitOnGondolaf(HenchbotGondola_WaitOnGondola *self, float dt)
{
    Moby *moby = self->machine->moby;
    HenchbotState *state = moby->state;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, RandomBelow(2) ? 2 : 3, 0.125f, 0, 1, 0.0f);
    if (Lvl04GondalaCombatCtrl_CheckIfTimeToJump__FP4Moby(state->controller)) {
        SetActiveState__12StateMachineP5State(self->machine, &state->jump);
        StartJump__27HenchbotGondola_GondolaJump15GondolaJumpTypeb(&state->jump, 0, 0);
    }
}
