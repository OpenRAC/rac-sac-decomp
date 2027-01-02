/* Update__28HenchbotGondola_ChargeAttackf -- 1400 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the gondola henchbot's charge: it winds up twice while turning to the player, charges, and
 * then hits the player, slides to a stop, or falls off its gondola. A henchbot that falls blows up
 * when it touches another gondola or leaves the arena.
 * After the explosion the flag that says whether a gondola was touched is worked out once more
 * and never read. The compiler removed this calculation. In the retail code it only shows in the
 * choice of two saved registers: the flag has the one that it would lose if its last use were the
 * test in front of the explosion.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                        /* 0x30 */
} MobyType;

typedef struct Anim {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} Anim;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    char pad_44[4];
    Anim *anim;                             /* 0x48 */
    char pad_4C[0xC];
    struct HenchbotState *state;            /* 0x58 */
    char pad_5C[0x14];
    float attackDelay;                      /* 0x70 */
} Moby;

typedef struct State {
    void *vtable;                           /* 0x00 */
    struct StateMachine *machine;           /* 0x04 */
    int unk_08;
} State;

typedef struct Navigate {
    char pad_00[8];
    float turnSpeed;                        /* 0x08 */
    float turnAngle;                        /* 0x0C */
    struct Trigger *bounds;                 /* 0x10 */
    char pad_14[0x24];
} Navigate;

typedef struct HenchbotState {
    char pad_00[0x5C];
    Navigate navigate;                      /* 0x5C */
    Moby *gondola;                          /* 0x94 */
    char pad_98[0x60];
    State idle;                             /* 0xF8 */
} HenchbotState;

typedef struct ChargeData {
    unsigned char windups;                  /* 0x00 */
    float time;                             /* 0x04 */
    float timeStep;                         /* 0x08 */
    unsigned int substate;                  /* 0x0C */
    VEC4 target;                            /* 0x10 */
} ChargeData;

typedef struct StateMachine {
    char pad_00[0xC];
    ChargeData *data;                       /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_ChargeAttack {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} HenchbotGondola_ChargeAttack;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char count;                    /* 0x08 */
    char pad_09[3];
    unsigned char id;                       /* 0x0C */
} SkillPointTempData;

struct NavigateParams;
struct SpringParams;
struct Trigger;

extern const struct SpringParams D_L11_002C56C0;
extern float G_yClampDist;
extern SkillPointTempData g_skillPointTempData;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern unsigned int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC3 *target, const struct SpringParams *spring);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *pos, float height, float *floor, int snap);
extern const struct NavigateParams *HenchbotShared_GetChargeRunNavParams__Fv(void);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const struct NavigateParams *params, unsigned int flags, float yClamp);
extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC3 *position, int clamp);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void HenchbotGondola_GoBoom__FP4Moby13HENCHBOT_BOOM(Moby *moby, int boom);
extern int AttackTarget__28HenchbotGondola_ChargeAttackP4Moby(HenchbotGondola_ChargeAttack *self, Moby *moby);
extern void ChangeSubstate__28HenchbotGondola_ChargeAttackUi(HenchbotGondola_ChargeAttack *self, unsigned int substate);

static __inline__ void SnapToFloor(VEC3 *pos)
{
    GU_ClampToFloor__FP4VEC3fPfb(pos, 1.0f, 0, 1);
}

static __inline__ void Advance(VEC3 *pos, const VEC3 *direction, float distance)
{
    pos->x += direction->x * distance;
    pos->y += direction->y * distance;
    pos->z += direction->z * distance;
}

/* Puts a position on the floor if there is one within the given height. Returns whether there is. */
static __inline__ unsigned char LandOnFloor(VEC3 *pos, const VEC3 *start, float height)
{
    VEC3 probe = *start;

    probe.y += height;
    if (GU_ClampToFloor__FP4VEC3fPfb(&probe, height, 0, 1)) {
        pos->y = probe.y;
        return 1;
    }
    return 0;
}

/* Blows the henchbot up if it touches another gondola or has left the arena. */
static __inline__ void ExplodeOnContact(Moby *moby, const VEC3 *pos, const HenchbotState *state)
{
    Moby *found[16];
    int hit = 0;
    int i;
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, pos, 0.4f, 0x229, 0x201, 16, 0);

    for (i = 0; i < count; i++) {
        if (found[i] != state->gondola && found[i]->type->id == 0xA30B6DFC) {
            hit = 1;
            break;
        }
    }
    if (hit || !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(state->navigate.bounds, pos)) {
        if ((unsigned int)(g_skillPointTempData.id - 1) < 63)
            g_skillPointTempData.count++;
        HenchbotGondola_GoBoom__FP4Moby13HENCHBOT_BOOM(moby, 0);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
    hit = hit && count != 0;
}

void Update__28HenchbotGondola_ChargeAttackf(HenchbotGondola_ChargeAttack *self, float dt)
{
    ChargeData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    MATRIX4 *matrix = &moby->matrix;
    HenchbotState *state = moby->state;
    VEC3 target;

    switch (data->substate) {
    case 0:
        if (MOBY_GetMobyAnimTime__FPC4Moby(moby) > 22.0f / 30.0f) {
            data->windups++;
            if (data->windups >= 2) {
                ChangeSubstate__28HenchbotGondola_ChargeAttackUi(self, 1);
            } else {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.1f, 0, 1, 0.0f);
                moby->anim->speed = 2.0f;
            }
        }
        ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(&moby->matrix, &state->navigate.turnSpeed, &state->navigate.turnAngle, &target, &D_L11_002C56C0);
        Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, (VEC3 *)&moby->matrix.pos, 1);
        break;
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ChangeSubstate__28HenchbotGondola_ChargeAttackUi(self, 2);
        } else {
            ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(&moby->matrix, &state->navigate.turnSpeed, &state->navigate.turnAngle, &target, &D_L11_002C56C0);
        }
        Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, (VEC3 *)&moby->matrix.pos, 1);
        break;
    case 2: {
        int moving = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(&state->navigate, moby, HenchbotShared_GetChargeRunNavParams__Fv(), 0, G_yClampDist);

        GU_DamageBreakables__FPC4VEC3fUi((VEC3 *)&moby->matrix.pos, 0.35f, 0);
        if (!Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, (VEC3 *)&moby->matrix.pos, 0)) {
            ChangeSubstate__28HenchbotGondola_ChargeAttackUi(self, 5);
        } else if (AttackTarget__28HenchbotGondola_ChargeAttackP4Moby(self, moby)) {
            ChangeSubstate__28HenchbotGondola_ChargeAttackUi(self, 3);
        } else if (!moving) {
            ChangeSubstate__28HenchbotGondola_ChargeAttackUi(self, 4);
        }
        break;
    }
    case 3:
        Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, (VEC3 *)&moby->matrix.pos, 1);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            moby->attackDelay = MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 75.0f;
            SetActiveState__12StateMachineP5State(self->machine, &state->idle);
        }
        break;
    case 4: {
        VEC3 *pos = (VEC3 *)&moby->matrix.pos;
        float t;

        data->time += data->timeStep;
        t = data->time;
        pos->x = (data->target.x - moby->matrix.pos.x) * t + moby->matrix.pos.x;
        pos->y = (data->target.y - moby->matrix.pos.y) * t + moby->matrix.pos.y;
        pos->z = (data->target.z - moby->matrix.pos.z) * t + moby->matrix.pos.z;
        Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, pos, 1);
        SnapToFloor(pos);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1) || data->time >= 1.0f) {
            moby->attackDelay = MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 75.0f;
            SetActiveState__12StateMachineP5State(self->machine, &state->idle);
        }
        break;
    }
    case 5: {
        VEC3 *pos;

        Advance((VEC3 *)&matrix->pos, (VEC3 *)&moby->matrix.forward, 0.25f);
        pos = (VEC3 *)&moby->matrix.pos;
        if (!LandOnFloor(pos, (VEC3 *)&matrix->pos, 0.1f)) {
            data->time += 0.02f;
            if (data->time > 0.16f)
                data->time = 0.16f;
        }
        moby->matrix.pos.y -= data->time;
        if (MOBY_GetMobyAnim__FPC4Moby(moby) == 13 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 22, 0.125f, 0, 1, 0.0f);
        ExplodeOnContact(moby, pos, state);
        break;
    }
    }
}
