/* Update__29HenchbotCarnival_ChargeAttackf -- 836 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the charge attack: winds up while turning to the target, charges, then
 * recovers from a hit or slides to its end position.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Anim {
    char pad_00[0x10];
    float speed; /* 0x10 */
} Anim;

typedef struct Navigate {
    char pad_00[0x8];
    float turnSpeed; /* 0x08 */
    float turnAngle; /* 0x0C */
} Navigate;

typedef struct State {
    int unk_00;
    struct StateMachine *machine; /* 0x04 */
} State;

typedef struct BotState {
    char pad_00[0x6C];
    State recover; /* 0x6C */
} BotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;           /* 0x30 */
    char pad_40[0x8];
    Anim *anim;         /* 0x48 */
    char pad_4C[0x8];
    Navigate *navigate; /* 0x54 */
    BotState *state;    /* 0x58 */
    char pad_5C[0x14];
    float attackDelay;  /* 0x70 */
} Moby;

typedef struct ChargeData {
    unsigned char windups; /* 0x00 */
    float blend;           /* 0x04 */
    float blendStep;       /* 0x08 */
    unsigned int substate; /* 0x0C */
    VEC3 end;              /* 0x10 */
} ChargeData;

typedef struct StateMachine {
    char pad_00[0xC];
    ChargeData *data; /* 0x0C */
    Moby *moby;       /* 0x10 */
} StateMachine;

typedef struct SpringParams {
    float unk_00;
    float unk_04;
} SpringParams;

typedef struct AudioEventParams {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    unsigned int unk_10;
    unsigned char unk_14;
} AudioEventParams;

struct NavigateParams;

extern SpringParams D_L10_002AE558;
extern AudioEventParams D_L10_002AE5E0;
extern float G_yClampDist;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(Moby *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern const struct NavigateParams *HenchbotShared_GetChargeRunNavParams__Fv(void);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const struct NavigateParams *params, unsigned int flags, float yClamp);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern int AttackTarget__29HenchbotCarnival_ChargeAttackP4Moby(State *self, Moby *moby);
extern void ChangeSubstate__29HenchbotCarnival_ChargeAttackUi(State *self, unsigned int substate);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC4 *pos, unsigned int type, int flag);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(Navigate *navigate, VEC4 *position);

static __inline__ void SnapToFloor(VEC4 *pos)
{
    GU_ClampToFloor__FP4VEC3fPfb(pos, 1.0f, 0, 1);
}

static __inline__ void TurnToTarget(Moby *moby, Navigate *navigate)
{
    VEC3 target;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &navigate->turnSpeed, &navigate->turnAngle, &target, &D_L10_002AE558);
}

void Update__29HenchbotCarnival_ChargeAttackf(State *self, float dt)
{
    ChargeData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;
    BotState *state = moby->state;

    switch (data->substate) {
    case 0:
        if (MOBY_GetMobyAnimTime__FPC4Moby(moby) > 0.73333335f) {
            data->windups++;
            if (data->windups >= 2) {
                ChangeSubstate__29HenchbotCarnival_ChargeAttackUi(self, 1);
            } else {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.1f, 0, 1, 0.0f);
                moby->anim->speed *= 2.0f;
            }
        }
        TurnToTarget(moby, navigate);
        break;
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ChangeSubstate__29HenchbotCarnival_ChargeAttackUi(self, 2);
        } else {
            TurnToTarget(moby, navigate);
        }
        break;
    case 2: {
        int moving = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, HenchbotShared_GetChargeRunNavParams__Fv(), 0, G_yClampDist);

        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.4f, 0.4f, 0);
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.4f, 0.4f, 0);
        if (AttackTarget__29HenchbotCarnival_ChargeAttackP4Moby(self, moby)) {
            ChangeSubstate__29HenchbotCarnival_ChargeAttackUi(self, 3);
        } else if (!moving) {
            ChangeSubstate__29HenchbotCarnival_ChargeAttackUi(self, 4);
        }
        break;
    }
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            AudioEvent_Create__FffffPC4VEC3Uib(D_L10_002AE5E0.unk_00, D_L10_002AE5E0.unk_04, D_L10_002AE5E0.unk_08, D_L10_002AE5E0.unk_0C, &moby->pos, D_L10_002AE5E0.unk_10, D_L10_002AE5E0.unk_14);
            moby->attackDelay = MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 75.0f;
            SetActiveState__12StateMachineP5State(self->machine, &state->recover);
        }
        break;
    case 4: {
        VEC4 *pos = &moby->pos;
        float t;

        data->blend += data->blendStep;
        t = data->blend;
        pos->x = (data->end.x - moby->pos.x) * t + moby->pos.x;
        pos->y = (data->end.y - moby->pos.y) * t + moby->pos.y;
        pos->z = (data->end.z - moby->pos.z) * t + moby->pos.z;
        SnapToFloor(pos);
        Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(navigate, pos);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1) || data->blend >= 1.0f) {
            moby->attackDelay = MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 75.0f;
            SetActiveState__12StateMachineP5State(self->machine, &state->recover);
        }
        break;
    }
    }
}
