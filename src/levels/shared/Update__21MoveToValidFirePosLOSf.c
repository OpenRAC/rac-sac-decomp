/* Update__21MoveToValidFirePosLOSf -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an enemy towards a position with a line of sight to fire from: chases the target while it is out of
 * reach, turns towards it or changes state once in range, then navigates.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SpringParams {
    float stiffness;                /* 0x00 */
    float damping;                  /* 0x04 */
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turn;              /* 0x0C */
} NavigateParams;

typedef struct Navigate {
    char pad_00[8];
    float angle;                    /* 0x08 */
    float turnSpeed;                /* 0x0C */
} Navigate;

struct MATRIX4;
struct Moby;
struct State;

typedef struct StateMachine {
    char pad_00[0xC];
    int *result;                    /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct MoveToValidFirePosLOSConfig {
    char pad_00[0x1C];
    const NavigateParams *navigate; /* 0x1C */
} MoveToValidFirePosLOSConfig;

typedef struct MoveToValidFirePosLOS {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    Navigate *navigate;             /* 0x0C */
    const MoveToValidFirePosLOSConfig *config; /* 0x10 */
    struct Moby *controller;        /* 0x14 */
    unsigned char *slot;            /* 0x18 */
    struct State *fireState;        /* 0x1C */
} MoveToValidFirePosLOS;

extern float G_yClampDist;

extern int EnemyController_UpdateChase__FP4MobyUi(struct Moby *controller, unsigned int slot);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);
extern void GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(struct MATRIX4 *matrix, float *angle,
    float *speed, unsigned int target, const SpringParams *params);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int target);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, struct Moby *moby,
    const NavigateParams *params, unsigned int flags, float yClamp);
extern void MOBY_Moved__FP4Moby(struct Moby *moby);

void Update__21MoveToValidFirePosLOSf(MoveToValidFirePosLOS *self, float dt)
{
    struct Moby *moby;

    (*self->machine->result)--;
    moby = self->machine->moby;
    if (self->controller != 0) {
        int status = EnemyController_UpdateChase__FP4MobyUi(self->controller, *self->slot);

        if (status == 2 || status == 3) {
            if (self->fireState != 0)
                SetActiveState__12StateMachineP5State(self->machine, self->fireState);
            else
                GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams((struct MATRIX4 *)moby,
                    &self->navigate->angle, &self->navigate->turnSpeed, 0, &self->config->navigate->turn);
        }
    } else {
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, ENEMYTARGET_GetTargetPos__FUi(0), 1);
    }
    Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self->navigate, moby, self->config->navigate, 0,
                                                               G_yClampDist);
    MOBY_Moved__FP4Moby(moby);
}
