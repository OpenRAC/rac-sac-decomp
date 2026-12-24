/* Update__25HenchbotCarnival_JumpDownf -- 696 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the jump down: waits, takes off, follows a curve to the landing point
 * while turning towards it, then hands the henchbot to its enemy controller.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
    char pad_40[0x14];
    void *params;           /* 0x54 */
    void *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;     /* 0x64 */
} Moby;

typedef struct JumpDownData {
    float delay;            /* 0x00 */
    unsigned int substate;  /* 0x04 */
    VEC3 start;             /* 0x08 */
    VEC3 end;               /* 0x14 */
    VEC3 control;           /* 0x20 */
    float t;                /* 0x2C */
} JumpDownData;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpDownData *data;     /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct HenchbotCarnival_JumpDown {
    int unk_00;
    StateMachine *machine;  /* 0x04 */
} HenchbotCarnival_JumpDown;

typedef struct ControllerState {
    char pad_00[0x188];
    int landedCount;        /* 0x188 */
} ControllerState;

typedef struct Navigate {
    char pad_00[8];
    float turnSpeed;        /* 0x08 */
    float turnAngle;        /* 0x0C */
    char pad_10[0x2C];
    Moby *controller;       /* 0x3C */
} Navigate;

typedef struct HenchbotCarnivalContent {
    char pad_00[0x54];
    int slot;               /* 0x54 */
    char pad_58[0x14];
    char goToTarget[1];     /* 0x6C, state */
} HenchbotCarnivalContent;

struct SpringParams;

extern const struct SpringParams D_L10_002AE558;

extern int rand(void);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int a, int b, float start);

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const struct SpringParams *spring);
extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(Navigate *navigate, VEC4 *position);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);
extern void ChangeSubstate__25HenchbotCarnival_JumpDownUi(HenchbotCarnival_JumpDown *self, unsigned int substate);

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ void CurvePoint(VEC3 *out, const VEC3 *start, const VEC3 *control, const VEC3 *end, float t)
{
    float s = 1.0f - t;
    float a = s * s;
    float b = s * (2.0f * t);
    float c = t * t;

    out->x = start->x * a + control->x * b + end->x * c;
    out->y = start->y * a + control->y * b + end->y * c;
    out->z = start->z * a + control->z * b + end->z * c;
}

void Update__25HenchbotCarnival_JumpDownf(HenchbotCarnival_JumpDown *self, float dt)
{
    JumpDownData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->params;
    HenchbotCarnivalContent *content = moby->state;
    int airborne = 1;

    switch (data->substate) {
    case 0:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, RandomInt(2) ? 2 : 3, 0.125f, 0, 1, 0.0f);
        }
        data->delay -= 1.0f;
        if (data->delay <= 0.0f) {
            ChangeSubstate__25HenchbotCarnival_JumpDownUi(self, 1);
        }
        break;
    case 1:
        if (MOBY_GetMobyAnimTime__FPC4Moby(moby) < 0.2f) {
            airborne = 0;
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ChangeSubstate__25HenchbotCarnival_JumpDownUi(self, 2);
        }
        /* fall through */
    case 2:
        if (airborne) {
            data->t += 0.1f;
            CurvePoint((VEC3 *)&moby->pos, &data->start, &data->control, &data->end, data->t);
            GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &navigate->turnSpeed, &navigate->turnAngle, &data->end, &D_L10_002AE558);
            if (data->t >= 1.0f) {
                ChangeSubstate__25HenchbotCarnival_JumpDownUi(self, 3);
            }
        }
        break;
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(navigate, &moby->pos);
            ((ControllerState *)navigate->controller->state)->landedCount--;
            content->slot = EnemyController_Add__FP4MobyT0P8Navigateff(navigate->controller, moby, navigate, 0.4f, 0.4f);
            SetActiveState__12StateMachineP5State(self->machine, content->goToTarget);
        }
        break;
    }
}
