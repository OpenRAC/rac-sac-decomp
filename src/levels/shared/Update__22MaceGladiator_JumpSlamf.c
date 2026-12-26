/* Update__22MaceGladiator_JumpSlamf -- 1716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the gladiator's jumping slam: during the jump he moves ahead and falls until he
 * reaches the ground; when he lands, he hits the player near the mace and sends out a shock wave.
 * The retail code also sets the fourth component of the points and keeps the surface found
 * below them; nothing reads these. The differences to the player's position are also stored and
 * never read back.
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
    char pad_00[0x2C];
    int shockWave;                  /* 0x2C */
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
    char pad_00[0x31];
    unsigned char inAir;            /* 0x31 */
    char pad_32[2];
} Navigate;

typedef struct JumpSlamConfig {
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
} JumpSlamConfig;

typedef struct JumpSlamTuning {
    int unk_00;                     /* 0x00 */
    float maxDistance;              /* 0x04 */
    int unk_08;                     /* 0x08 */
    float cooldown;                 /* 0x0C */
} JumpSlamTuning;

typedef struct JumpSlam {
    int unk_00;                     /* 0x00 */
    ArenaStateMachine *machine;     /* 0x04 */
    char pad_08[8];
    const JumpSlamConfig *config; /* 0x10 */
    const JumpSlamTuning *tuning; /* 0x14 */
    Navigate *navigate;             /* 0x18 */
    float cooldown;                 /* 0x1C */
    char pad_20[4];
    unsigned char phase;            /* 0x24 */
    float fallSpeed;                /* 0x28 */
} JumpSlam;

typedef struct CollSurfaceInfo {
    char data[0x20];
} CollSurfaceInfo;

typedef struct FlatShockWave_Params FlatShockWave_Params;
extern const AnimData D_L03_002D4FE8;
extern const AnimData D_L03_002D4FF8;
extern const NavigateParams D_L03_002D4DD8[];
extern const NavigateParams D_L03_002D4EF8[];
extern FlatShockWave_Params D_L03_003D6D38;
extern int D_L03_00294CD0;
extern float D_L03_00302A44;
extern int G_levelId;
extern VEC4 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(JumpSlam *self, const AnimData *anim, int restart, int loop, float time);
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

extern void MOBY_Moved__FP4Moby(Moby *moby);

extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *distance, CollSurfaceInfo *surface, const VEC4 *pos, float bottom, int mask, int flags);

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern int FlatShockWave_Spawn__FP4VEC3P20FlatShockWave_Paramsi(VEC4 *pos, FlatShockWave_Params *params, int system);
extern void Update__24MaceGladiator_ChargeSlamf(JumpSlam *self, float dt);
extern void Update__13ArenaBehaviorf(JumpSlam *self, float dt);

static __inline__ unsigned int GetModelHash(const Moby *moby)
{
    return moby->type->forms[moby->form].modelHash;
}

static __inline__ unsigned char IsGiant(const Moby *moby)
{
    return GetModelHash(moby) == 0x51798081;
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

/* Square of the distance between two points on the ground plane. */
static __inline__ float FlatDistanceSquared(const VEC4 *a, const VEC4 *b)
{
    VEC2 delta;

    FlatDelta(&delta, a, b);
    return delta.x * delta.x + delta.y * delta.y;
}

/* Measures the distance to the floor below a point. */
static __inline__ float GetFloorDistance(const VEC4 *pos)
{
    CollSurfaceInfo surface;
    float distance;

    MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &surface, pos, pos->y - D_L03_00302A44, 0x38, 0);
    return distance;
}

void Update__22MaceGladiator_JumpSlamf(JumpSlam *self, float dt)
{
    SlowMotion *slowMotion = &self->machine->slowMotion;
    MobyMover *mover = &self->machine->mover;
    Moby *moby = self->machine->moby;
    ArenaBlackboard *blackboard = self->machine->blackboard;
    ArenaMaceGladiatorContent *content = moby->state;
    int isGiant = IsGiant(moby);
    VEC4 point;

    if (moby->phase == 3) {
        if (blackboard->attackState == 3 || blackboard->attackState == 5) {
            if (self->phase == 4) {
                PointAhead(&point, &moby->forward, 5.0f, &moby->pos);
                point.y = 0.0f;
                point.w = 1.0f;
                Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &point, 1);
                GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->height, self->config->reach, 0);
                Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
                    &blackboard->speed, moby, self->navigate, &D_L03_002D4DD8[isGiant],
                    self->config->spring, slowMotion, mover);
                if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                    self->navigate->inAir = 3;
                    self->phase = 5;
                    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, &D_L03_002D4FE8, 0, 1, 0.0f);
                }
            } else if (self->phase == 5) {
                float drop;
                float distance;

                PointAhead(&point, &moby->forward, 5.0f, &moby->pos);
                point.y = 0.0f;
                point.w = 1.0f;
                Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &point, 1);
                Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
                    &blackboard->speed, moby, self->navigate, &D_L03_002D4EF8[isGiant],
                    self->config->spring, slowMotion, mover);
                if (slowMotion != 0) {
                    moby->pos.y += self->fallSpeed * dt * slowMotion->scale;
                    self->fallSpeed -= slowMotion->scale * 9.8f;
                    drop = __builtin_fabsf(self->fallSpeed * dt * slowMotion->scale);
                } else {
                    moby->pos.y += self->fallSpeed * dt;
                    self->fallSpeed -= 9.8f;
                    drop = __builtin_fabsf(self->fallSpeed * dt);
                }
                MOBY_Moved__FP4Moby(moby);
                GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->height, self->config->reach, 0);
                distance = GetFloorDistance(&moby->pos);
                if (distance <= 0.5f || (self->fallSpeed < 0.0f && distance < drop)) {
                    self->navigate->inAir = 0;
                    GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 3.0f, 0, 1);
                    self->phase = 6;
                    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, &D_L03_002D4FF8, 0, 1, 0.0f);
                }
            } else {
                float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

                if (time >= 0.166666672f && time <= 0.233333334f) {
                    VEC4 *forward = &moby->forward;

                    PointAhead(&point, forward, self->config->reach, &moby->pos);
                    point.y = moby->pos.y + self->config->height;
                    point.w = 1.0f;
                    if (FlatDistanceSquared(&point, ENEMYTARGET_GetTargetPos__FUi(0)) <= self->config->radius * self->config->radius)
                        AttackTarget(moby, 0x0EB2EE86, &moby->pos, forward);
                }
                GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->height, self->config->reach, 0);
                if (content->shockWave == 0 && time >= 0.165666670f && time <= 0.167666674f) {
                    float distance;

                    PointAhead(&point, &moby->forward, self->config->reach, &moby->pos);
                    point.y = self->config->height;
                    distance = GetFloorDistance(&point);
                    point.y = self->config->height - distance + 0.1f;
                    content->shockWave = FlatShockWave_Spawn__FP4VEC3P20FlatShockWave_Paramsi(&point, &D_L03_003D6D38, D_L03_00294CD0);
                }
                if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                    self->cooldown = self->tuning->cooldown;
                    blackboard->attackState = 6;
                }
            }
        } else {
            Update__24MaceGladiator_ChargeSlamf(self, dt);
        }
        Update__13ArenaBehaviorf(self, dt);
    } else {
        Update__24MaceGladiator_ChargeSlamf(self, dt);
    }
}
