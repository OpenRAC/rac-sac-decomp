/* Update__15ArenaRushAttackf -- 1276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs an arena enemy's rush attack: aiming, winding up, charging at the target,
 * overshooting it and recovering.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct AnimData AnimData;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward; /* 0x20 */
    char pad_2C[4];
    VEC3 pos;     /* 0x30 */
} Moby;

typedef struct Navigate {
    char pad_00[0x1C];
    float step; /* 0x1C */
} Navigate;

typedef struct RushState {
    VEC3 target;             /* 0x00 */
    char pad_0C[4];
    float speed;             /* 0x10 */
    float travelled;         /* 0x14 */
    char pad_18[8];
    float lastDistance;      /* 0x20 */
    unsigned char mode;      /* 0x24 */
    unsigned char aimed;     /* 0x25 */
    unsigned char tracking;  /* 0x26 */
} RushState;

typedef struct ArenaContext {
    char pad_00[0xC];
    RushState *state;    /* 0x0C */
    Moby *moby;          /* 0x10 */
    char slowMotion[20]; /* 0x14 */
    char mover[4];       /* 0x28 */
} ArenaContext;

typedef struct RushConfig {
    const AnimData *windUpAnim;  /* 0x00 */
    const AnimData *chargeAnim;  /* 0x04 */
    const AnimData *hitAnim;     /* 0x08 */
    const AnimData *recoverAnim; /* 0x0C */
    char pad_10[4];
    float damageHeight;          /* 0x14 */
    char pad_18[4];
    float damageRadius;          /* 0x1C */
    char pad_20[4];
    const void *navParams;       /* 0x24 */
    const void *navSpring;       /* 0x28 */
} RushConfig;

typedef struct RushTuning {
    float lockDistance;     /* 0x00 */
    float maxDistance;      /* 0x04 */
    float overshoot;        /* 0x08 */
    float delay;            /* 0x0C */
    char pad_10[9];
    unsigned char noTurn;   /* 0x19 */
    char pad_1A;
    unsigned char keepAim;  /* 0x1B */
} RushTuning;

typedef struct ArenaRushAttack {
    char pad_00[4];
    ArenaContext *context; /* 0x04 */
    char pad_08[8];
    RushConfig *config;    /* 0x10 */
    RushTuning *tuning;    /* 0x14 */
    Navigate *navigate;    /* 0x18 */
    float delay;           /* 0x1C */
} ArenaRushAttack;

struct AnimData {
    int id; /* 0x00 */
};

extern const AnimData g_AnimData_None;

extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaRushAttack *self, const AnimData *anim, int restart, int loop, float time);
extern void TrackToTarget__15ArenaRushAttack(ArenaRushAttack *self);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC3(unsigned int index, const VEC3 *pos, VEC3 *dir);
extern void func_L03_155930(Moby *moby, Navigate *navigate, const VEC3 *target);
extern int Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(float *speed, Moby *moby, Navigate *navigate, const void *params, const void *spring, const void *slowMotion, void *mover);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *matrix, float radius, float height, unsigned int flags);
extern int CheckTarget__15ArenaRushAttackP4Mobyb(ArenaRushAttack *self, Moby *moby, int moving);
extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern void Update__13ArenaBehaviorf(ArenaRushAttack *self, float dt);

static __inline__ float Square(float x)
{
    return x * x;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *dir, float s)
{
    v->x += dir->x * s;
    v->y += dir->y * s;
    v->z += dir->z * s;
}

void Update__15ArenaRushAttackf(ArenaRushAttack *self, float dt)
{
    RushState *state = self->context->state;
    Moby *moby = self->context->moby;
    void *mover = self->context->mover;
    void *slowMotion = self->context->slowMotion;

    self->delay = self->tuning->delay * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
    switch (state->mode) {
    case 0:
        TrackToTarget__15ArenaRushAttack(self);
        if (state->aimed) {
            if (self->config->windUpAnim != &g_AnimData_None) {
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->windUpAnim, 0, 1, 0.0f);
                state->mode = 1;
            } else {
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->chargeAnim, 0, 1, 0.0f);
                state->mode = 2;
            }
        }
        break;
    case 1:
        if (self->tuning->keepAim) {
            state->aimed = 0;
            TrackToTarget__15ArenaRushAttack(self);
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->chargeAnim, 0, 1, 0.0f);
            state->mode = 2;
        }
        break;
    case 2: {
        VEC3 dir;
        int arrived;

        if (state->tracking) {
            CopyVec(&state->target, ENEMYTARGET_GetTargetPos__FUi(0));
            func_L03_155930(moby, self->navigate, &state->target);
            if (DistanceSquared(&state->target, &moby->pos) < Square(self->tuning->lockDistance)) {
                state->tracking = 0;
            }
        } else {
            func_L03_155930(moby, self->navigate, &state->target);
        }
        arrived = Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
            &state->speed, moby, self->navigate, self->config->navParams, self->config->navSpring, slowMotion, mover);
        state->travelled += self->navigate->step;
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->damageRadius, self->config->damageHeight, 0);
        ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC3(0, &moby->pos, &dir);
        if (CheckTarget__15ArenaRushAttackP4Mobyb(self, moby, 1)) {
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->hitAnim, 0, 1, 0.0f);
            state->mode = 3;
        } else if (!arrived || state->travelled >= self->tuning->maxDistance
                   || (!self->tuning->noTurn && dir.x * moby->forward.x + dir.z * moby->forward.z < 0.0f)
                   || CheckTarget__15ArenaRushAttackP4Mobyb(self, moby, 0)) {
            if (self->tuning->overshoot <= 0.0f) {
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->recoverAnim, 0, 1, 0.0f);
                state->mode = 5;
            } else {
                state->mode = 4;
                AddScaled(&state->target, &moby->forward, self->tuning->overshoot);
            }
        }
        break;
    }
    case 4: {
        int moving;
        float distance;

        func_L03_155930(moby, self->navigate, &state->target);
        moving = Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
            &state->speed, moby, self->navigate, self->config->navParams, self->config->navSpring, slowMotion, mover);
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->damageRadius, self->config->damageHeight, 0);
        distance = DistanceSquared(&state->target, &moby->pos);
        if (CheckTarget__15ArenaRushAttackP4Mobyb(self, moby, 1)) {
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->hitAnim, 0, 1, 0.0f);
            state->mode = 3;
        } else if (!moving || !GU_IsOnScreen__FPC4VEC3(&moby->pos) || state->lastDistance + 1.5f < distance) {
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->recoverAnim, 0, 1, 0.0f);
            state->mode = 5;
        }
        state->lastDistance = distance;
        break;
    }
    case 3:
    case 5:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            state->mode = 6;
        }
        break;
    }
    Update__13ArenaBehaviorf(self, dt);
}
