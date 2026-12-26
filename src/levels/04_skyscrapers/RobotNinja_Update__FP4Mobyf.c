/* RobotNinja_Update__FP4Mobyf -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a robot ninja: starts the takedown when it can, runs the state machine,
 * emits the smoke trail and fails the skill point when the ninja is active in any
 * other state than the ones allowed.
 */

typedef struct State {
    char pad_00[4];
} State;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
} StateMachine;

typedef struct SmokeConfig SmokeConfig;

typedef struct NinjaSmokeSpiralGroup {
    char pad_00[0x18];
    const SmokeConfig *config;              /* 0x18 */
} NinjaSmokeSpiralGroup;

typedef struct NinjaContent {
    char pad_000[0x20];
    StateMachine machine;                   /* 0x020 */
    char pad_028[0x3C];
    State state_064;                        /* 0x064 */
    char pad_068[0x1A0];
    State state_208;                        /* 0x208 */
    char pad_20C[0x20];
    NinjaSmokeSpiralGroup smoke;            /* 0x22C */
    State takedown;                         /* 0x248 */
    char pad_24C[0x85];
    signed char smokeFrames;                /* 0x2D1 */
} NinjaContent;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    NinjaContent *content;                  /* 0x58 */
} Moby;

extern unsigned char g_skillPointTempData[];
extern int CanActivate__13EnemyTakeDown(State *self);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void Update__12StateMachinef(StateMachine *machine, float dt);
extern void NinjaSmokeSpiral_Emit__FP21NinjaSmokeSpiralGroupUi(NinjaSmokeSpiralGroup *group, unsigned int count);

static __inline__ StateMachine *GetStateMachine(NinjaContent *self)
{
    return &self->machine;
}

static __inline__ State *GetActiveState(StateMachine *self)
{
    return self->current;
}

/* Starts the takedown unless it is already running. */
static __inline__ void TryActivate(StateMachine *machine, State *state)
{
    if (machine->current != state && CanActivate__13EnemyTakeDown(state)) {
        SetActiveState__12StateMachineP5State(machine, state);
    }
}

void RobotNinja_Update__FP4Mobyf(Moby *self, float dt)
{
    NinjaContent *content = self->content;

    TryActivate(GetStateMachine(content), &content->takedown);
    Update__12StateMachinef(GetStateMachine(content), dt);
    if (content->smokeFrames >= 0 && content->smoke.config != 0) {
        content->smokeFrames--;
        NinjaSmokeSpiral_Emit__FP21NinjaSmokeSpiralGroupUi(&content->smoke, 10);
    }
    if (g_skillPointTempData[0xD] > 0 && g_skillPointTempData[0xD] < 0x40) {
        State *active = GetActiveState(GetStateMachine(content));

        if ((self->mode == 0 || self->mode == 5) && active != &content->state_064
            && active != &content->state_208 && active != &content->takedown) {
            g_skillPointTempData[0xD] = 0x80;
        }
    }
}
