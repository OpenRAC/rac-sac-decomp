/* CasinoGuard_Update__FP4Mobyf -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a casino guard: while he is gone, counts down to his respawn;
 * otherwise runs his state machine and, when he is idle, on patrol or at his
 * post, lets him raise the alarm if he sees the player.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

struct Alert_Config;

typedef struct State {
    char pad_00[0x14];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    char pad_08[0xC];
} StateMachine;

typedef struct CasinoGuardParams {
    char pad_00[0x51];
    unsigned char field_51;         /* 0x51 */
} CasinoGuardParams;

typedef struct CasinoGuardState {
    char pad_000[0xD9];
    unsigned char respawning;       /* 0x0D9 */
    char pad_0DA[2];
    float respawnTimer;             /* 0x0DC */
    char pad_0E0[4];
    StateMachine machine;           /* 0x0E4 */
    State state_F8;                 /* 0x0F8 */
    State patrol;                   /* 0x10C */
    char pad_120[0x98];
    State alarmed;                  /* 0x1B8 */
    char pad_1CC[0xC];
    State idle;                     /* 0x1D8 */
} CasinoGuardState;

typedef struct Moby {
    VEC4 matrix[4];                 /* 0x00 */
    char pad_40[0x14];
    CasinoGuardParams *params;      /* 0x54 */
    CasinoGuardState *state;        /* 0x58 */
} Moby;

extern const struct Alert_Config D_L13_0029CAC8;

extern void CasinoGuard_Respawn__FP4Moby(Moby *self);
extern void Update__12StateMachinef(StateMachine *self, float deltaTime);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern Moby *ENEMYTARGET_GetTargetMoby__FUi(unsigned int target);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *out, int predict, int useBone);
extern int Alert_CanEnemySeeHeroNoAlertMoby__FP4MobyPC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(Moby *moby, const VEC4 *matrix, const VEC4 *target, const struct Alert_Config *config, int flag, unsigned int mask);

static __inline__ int IsInState(const StateMachine *machine, const State *state)
{
    return machine->current == state;
}

void CasinoGuard_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    CasinoGuardState *state = self->state;
    CasinoGuardParams *params = self->params;

    if (state->respawning) {
        state->respawnTimer -= deltaTime;
        if (state->respawnTimer <= 0.0f)
            CasinoGuard_Respawn__FP4Moby(self);
    } else {
        unsigned int mask = 1;
        VEC4 target;

        Update__12StateMachinef(&state->machine, deltaTime);
        if (params->field_51)
            mask = 4;
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(ENEMYTARGET_GetTargetMoby__FUi(0), &target, 0, 1);
        if (IsInState(&state->machine, &state->state_F8) || IsInState(&state->machine, &state->patrol)
            || IsInState(&state->machine, &state->idle)) {
            if (Alert_CanEnemySeeHeroNoAlertMoby__FP4MobyPC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
                    self, self->matrix, &target, &D_L13_0029CAC8, 0, mask))
                SetActiveState__12StateMachineP5State(&state->machine, &state->alarmed);
        }
    }
}
