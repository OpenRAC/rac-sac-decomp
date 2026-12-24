/* Update__24MaceGladiator_ChargeSlamf -- 2080 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the gladiator's charging slam: it turns to the player and winds up, then
 * charges at him, slams its mace when close enough and recovers.
 *
 * The slow motion pointer is the address of a member and never null, yet it is tested
 * twice; the original code performs both tests.
 * The w component of a local vector is stored and not read, as in the retail code.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct AnimData {
    int anim;                       /* 0x00 */
    char pad_04[0xC];
} AnimData;

typedef struct State {
    char pad_00[0x14];
} State;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int modelHash;         /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct ArenaMaceGladiatorContent {
    char pad_000[0x34];
    State *active;                  /* 0x034 */
    char pad_038[0x198];
    State superSlam;                /* 0x1D0 */
} ArenaMaceGladiatorContent;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    ArenaMaceGladiatorContent *state;   /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct SlowMotion {
    int unk_00;                     /* 0x00 */
    float scale;                    /* 0x04 */
    char pad_08[0xC];
} SlowMotion;

typedef struct MobyMover {
    int unk_00;                     /* 0x00 */
} MobyMover;

typedef struct ArenaBlackboard {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
    float travelled;                /* 0x14 */
    char pad_18[0xC];
    unsigned char attackState;      /* 0x24 */
    unsigned char aimed;            /* 0x25 */
    unsigned char tracking;         /* 0x26 */
} ArenaBlackboard;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    ArenaBlackboard *blackboard;    /* 0x0C */
    Moby *moby;                     /* 0x10 */
    SlowMotion slowMotion;          /* 0x14 */
    MobyMover mover;                /* 0x28 */
} ArenaStateMachine;

typedef struct SpringParams {
    float unk_00;                   /* 0x00 */
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turn;              /* 0x0C */
    char pad_18[0x18];
} NavigateParams;

typedef struct NavSpring NavSpring;

typedef struct Navigate {
    float x;                        /* 0x00 */
    float z;                        /* 0x04 */
    char pad_08[0x14];
    float step;                     /* 0x1C */
} Navigate;

typedef struct ChargeSlamConfig {
    const AnimData *windUpAnim;     /* 0x00 */
    const AnimData *chargeAnim;     /* 0x04 */
    const AnimData *hitAnim;        /* 0x08 */
    const AnimData *recoverAnim;    /* 0x0C */
    char pad_10[4];
    float reach;                    /* 0x14 */
    float radius;                   /* 0x18 */
    float height;                   /* 0x1C */
    char pad_20[4];
    const NavigateParams *navParams;    /* 0x24 */
    const NavSpring *spring;        /* 0x28 */
} ChargeSlamConfig;

typedef struct ChargeSlamTuning {
    int unk_00;                     /* 0x00 */
    float maxDistance;              /* 0x04 */
    int unk_08;                     /* 0x08 */
    float cooldown;                 /* 0x0C */
} ChargeSlamTuning;

typedef struct ChargeSlam {
    int unk_00;                     /* 0x00 */
    ArenaStateMachine *machine;     /* 0x04 */
    char pad_08[8];
    const ChargeSlamConfig *config; /* 0x10 */
    const ChargeSlamTuning *tuning; /* 0x14 */
    Navigate *navigate;             /* 0x18 */
    float cooldown;                 /* 0x1C */
} ChargeSlam;

typedef struct TurnState {
    float angle;                    /* 0x00 */
    float speed;                    /* 0x04 */
} TurnState;

extern TurnState D_L03_003DC7B8;
extern const AnimData D_L03_002D4F78;
extern const AnimData D_L03_002D4F88;
extern const NavigateParams D_L03_002D4E38[];
extern int G_levelId;

extern float sqrtf(float x);
extern VEC4 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(
    Moby *matrix, float *angle, float *speed, const VEC4 *dir, const SpringParams *spring);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ChargeSlam *self, const AnimData *anim, int restart, int loop, float time);
extern void Begin__15ArenaRushAttack(ChargeSlam *self);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC4 *pos, int now);
extern int Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
    float *speed, Moby *moby, Navigate *navigate, const NavigateParams *params,
    const NavSpring *spring, const SlowMotion *slowMotion, MobyMover *mover);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern void ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(
    unsigned int index, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);
extern void Update__13ArenaBehaviorf(ChargeSlam *self, float dt);

static __inline__ unsigned int GetModelHash(const Moby *moby)
{
    return moby->type->forms[moby->form].modelHash;
}

static __inline__ unsigned char IsGiant(const Moby *moby)
{
    return GetModelHash(moby) == 0x51798081;
}

static __inline__ float Square(float x)
{
    return x * x;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC4 *out, const VEC4 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSquared < 9.5367432e-07f)
        return;
    scale = 1.0f / sqrtf(lengthSquared);
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void SetVector(VEC4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void SetPoint(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static __inline__ float DistanceSquared(const VEC4 *a, const VEC4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

/* Finds the point a given distance ahead; the height is left to the caller. */
static __inline__ void PointAhead(VEC4 *out, const VEC4 *forward, float distance, const VEC4 *pos)
{
    out->x = pos->x + forward->x * distance;
    out->z = pos->z + forward->z * distance;
}

/* Difference of two points on the ground plane. */
static __inline__ void FlatDelta(VEC2 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

/* Hits the player with the strength of one of the gladiator's attacks. */
static __inline__ void AttackTarget(Moby *moby, unsigned int attack, VEC4 *pos, VEC4 *dir)
{
    float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(GetModelHash(moby), attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    int type = ENEMYSTATS_GetAttackType__FUiUiUib(GetModelHash(moby), attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(GetModelHash(moby), attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

    ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(0, damage, type, strength, pos, dir, moby);
}

/* Keeps the charge aimed at the player until the gladiator gets close to him. */
static __inline__ void FollowTarget(ChargeSlam *self, Moby *moby, ArenaBlackboard *blackboard)
{
    VEC4 point;

    SetPoint(&point, ENEMYTARGET_GetTargetPos__FUi(0));
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &point, 1);
    if (DistanceSquared(&point, &moby->pos) < Square(self->config->radius))
        blackboard->tracking = 0;
}

/* Ends the charge: slams when the player is near, recovers when he got away. */
static __inline__ void CheckChargeEnd(ChargeSlam *self, Moby *moby, ArenaBlackboard *blackboard,
                                      ArenaMaceGladiatorContent *content, int moving)
{
    float range;
    float facing;
    VEC2 delta;

    FlatDelta(&delta, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
    facing = delta.x * moby->forward.x + delta.y * moby->forward.z;
    range = 9.0f;
    if (content->active == &content->superSlam)
        range = 5.0f;
    if (delta.x * delta.x + delta.y * delta.y <= range * range) {
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->hitAnim, 0, 1, 0.0f);
        blackboard->attackState = 3;
    } else if (!moving || blackboard->travelled >= self->tuning->maxDistance || facing < 0.0f) {
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->recoverAnim, 0, 1, 0.0f);
        blackboard->attackState = 5;
    }
}

void Update__24MaceGladiator_ChargeSlamf(ChargeSlam *self, float dt)
{
    SlowMotion *slowMotion = &self->machine->slowMotion;
    MobyMover *mover = &self->machine->mover;
    Moby *moby = self->machine->moby;
    ArenaBlackboard *blackboard = self->machine->blackboard;
    ArenaMaceGladiatorContent *content = moby->state;
    int isGiant = IsGiant(moby);
    VEC4 target;
    SpringParams spring;

    if (moby->phase != 3) {
        Subtract(&target, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
        Normalize(&target, &target);
        if (slowMotion != 0) {
            spring.unk_04 = self->config->navParams->turn.unk_04 * slowMotion->scale;
            spring.unk_00 = self->config->navParams->turn.unk_00 * slowMotion->scale;
            spring.unk_08 = self->config->navParams->turn.unk_08 * slowMotion->scale;
        } else {
            spring.unk_04 = self->config->navParams->turn.unk_04;
            spring.unk_00 = self->config->navParams->turn.unk_00;
            spring.unk_08 = self->config->navParams->turn.unk_08;
        }
        GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(
            moby, &D_L03_003DC7B8.angle, &D_L03_003DC7B8.speed, &target, &spring);
        if (moby->phase == 0) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                moby->timer = 1.0f;
                moby->phase = 1;
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, &D_L03_002D4F78, 0, 1, 0.0f);
            }
        } else if (moby->phase == 1) {
            float step = dt;

            if (slowMotion != 0)
                step = dt * slowMotion->scale;
            moby->timer -= step;
            if (moby->timer <= 0.0f) {
                moby->phase = 2;
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, &D_L03_002D4F88, 0, 1, 0.0f);
            }
        } else if (moby->phase == 2) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                moby->phase = 3;
                Begin__15ArenaRushAttack(self);
            }
        }
    } else {
        SetVector(&target, self->navigate->x, 0.0f, self->navigate->z, 1.0f);
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &target, 1);
        switch (blackboard->attackState) {
        case 0:
            blackboard->attackState = 1;
            break;
        case 1:
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->chargeAnim, 0, 1, 0.0f);
                blackboard->attackState = 2;
            }
            break;
        case 2: {
            int moving;

            if (blackboard->tracking)
                FollowTarget(self, moby, blackboard);
            moving = Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
                &blackboard->speed, moby, self->navigate, self->config->navParams,
                self->config->spring, slowMotion, mover);
            blackboard->travelled += self->navigate->step;
            GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->height, self->config->reach, 0);
            CheckChargeEnd(self, moby, blackboard, content, moving);
            break;
        }
        case 3:
        case 5: {
            float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
            VEC4 point;

            if (time >= 0.6f && time <= 0.9f) {
                VEC4 *forward = &moby->forward;
                VEC2 delta;

                PointAhead(&point, forward, self->config->reach, &moby->pos);
                point.y = moby->pos.y + self->config->height;
                point.w = 1.0f;
                FlatDelta(&delta, &point, ENEMYTARGET_GetTargetPos__FUi(0));
                if (delta.x * delta.x + delta.y * delta.y <= self->config->radius * self->config->radius)
                    AttackTarget(moby, 0x8592F2C3, &moby->pos, forward);
            }
            GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->height, self->config->reach, 0);
            if (time <= 1.2f) {
                PointAhead(&point, &moby->forward, 5.0f, &moby->pos);
                point.y = 0.0f;
                point.w = 1.0f;
                Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &point, 1);
                Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
                    &blackboard->speed, moby, self->navigate, &D_L03_002D4E38[isGiant],
                    self->config->spring, slowMotion, mover);
            }
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                self->cooldown = self->tuning->cooldown;
                blackboard->attackState = 6;
            }
            break;
        }
        }
        Update__13ArenaBehaviorf(self, dt);
    }
}
