/* Update__19ArenaMeleeEtiquettef -- 1872 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs an arena enemy that waits for its turn to attack: it chases the player, then
 * stands, taunts or strafes around until the next attack is chosen.
 */

typedef struct VEC2 { float x, z; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} Moby;

typedef struct SlowMotion {
    int unk_00;
    float scale;                /* 0x04 */
} SlowMotion;

typedef struct MobyMover MobyMover;
typedef struct AnimData AnimData;
typedef struct NavSpring NavSpring;

typedef struct SpringParams {
    float unk_00[2];
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turn;          /* 0x0C */
} NavigateParams;

typedef struct Navigate {
    VEC2 pos;                   /* 0x00 */
} Navigate;

enum {
    MODE_CHASE = 0,
    MODE_ATTACK = 1,
    MODE_WAIT = 2,
    MODE_STRAFE_RIGHT = 3,
    MODE_STRAFE_LEFT = 4,
    MODE_TAUNT = 5
};

typedef struct EtiquetteState {
    unsigned char lastStrafe;   /* 0x00 */
    unsigned char mode;         /* 0x01 */
    float speed;                /* 0x04 */
    float timer;                /* 0x08 */
    float angle;                /* 0x0C */
    float angleSpeed;           /* 0x10 */
    VEC2 direction;             /* 0x14 */
    VEC2 target;                /* 0x1C */
    int chase;                  /* 0x24 */
} EtiquetteState;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    EtiquetteState *state;      /* 0x0C */
    Moby *moby;                 /* 0x10 */
    SlowMotion slowMotion;      /* 0x14 */
    char pad_1C[0xC];
    char mover[4];              /* 0x28 */
} ArenaStateMachine;

typedef struct ArenaMeleeEtiquetteConfig {
    const AnimData *chaseAnim;  /* 0x00 */
    const AnimData *waitAnim;   /* 0x04 */
    const AnimData *rightAnim;  /* 0x08 */
    const AnimData *leftAnim;   /* 0x0C */
    const AnimData *tauntAnim;  /* 0x10 */
    float minStrafe;            /* 0x14 */
    float maxStrafe;            /* 0x18 */
    float tauntChance;          /* 0x1C */
    float delay;                /* 0x20 */
    unsigned char randomDelay;  /* 0x24 */
    float extraDelay;           /* 0x28 */
    float breakRadius;          /* 0x2C */
    float facing;               /* 0x30 */
    const NavigateParams *navigateParams; /* 0x34 */
    const NavSpring *navSpring; /* 0x38 */
} ArenaMeleeEtiquetteConfig;

typedef struct EnemyData {
    char pad_00[0x1A];
    unsigned short flags;       /* 0x1A */
    char pad_1C[4];
} EnemyData;

typedef struct EnemyController {
    char pad_00[0x58];
    EnemyData *enemies;         /* 0x58 */
} EnemyController;

typedef struct ArenaMeleeEtiquette {
    int unk_00;
    ArenaStateMachine *machine; /* 0x04 */
    char pad_08[8];
    const ArenaMeleeEtiquetteConfig *config; /* 0x10 */
    Navigate *navigate;         /* 0x14 */
    int unk_18;
    void *attack;               /* 0x1C */
    char pad_20[0x30];
    EnemyController *controller; /* 0x50 */
    unsigned int enemy;         /* 0x54 */
} ArenaMeleeEtiquette;

extern int EnemyController_UpdateChase__FP4MobyUi(EnemyController *controller, unsigned int enemy);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaMeleeEtiquette *self, const AnimData *anim, int loop, int restart, float start);
extern void Update__13ArenaBehaviorf(ArenaMeleeEtiquette *self, float dt);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern int rand(void);
extern float sqrtf(float x);
extern void func_L03_155930(Moby *moby, Navigate *navigate, VEC4 *pos);
extern void func_L03_155980(const SpringParams *params, const SlowMotion *slowMotion, SpringParams *out);
extern int Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
    float *speed, Moby *moby, Navigate *navigate, const NavigateParams *params, const NavSpring *spring,
    const SlowMotion *slowMotion, MobyMover *mover);
extern void func_L03_155D58(float *speed, Moby *moby, Navigate *navigate, const VEC2 *direction,
    const NavigateParams *params, const NavSpring *spring, const SlowMotion *slowMotion, MobyMover *mover);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *moby, float *angle, float *speed, const VEC3 *dir, const SpringParams *spring);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void CalculateNextAttack__19ArenaMeleeEtiquette(ArenaMeleeEtiquette *self);

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float ScaleTime(const SlowMotion *slowMotion, float dt)
{
    return slowMotion != 0 ? dt * slowMotion->scale : dt;
}

static __inline__ float RandomUpTo(float max)
{
    return max * Random();
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * Random();
}

static __inline__ void Flatten(VEC2 *out, const VEC4 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void FlattenNegated(VEC2 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->z = -in->z;
}

static __inline__ void AddFlat(VEC2 *out, const VEC4 *pos, const VEC2 *offset)
{
    out->x = pos->x + offset->x;
    out->z = pos->z + offset->z;
}

static __inline__ EnemyData *GetEnemy(EnemyData *enemies, unsigned int index)
{
    return &enemies[index];
}

static __inline__ int CanAttack(const EnemyData *enemy)
{
    int flags = enemy->flags;

    return (flags >> 1) & 1;
}

static __inline__ void Sub3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Set4(VEC4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void SetNavigatePos(Moby *moby, Navigate *navigate, const VEC2 *point)
{
    VEC4 pos;

    Set4(&pos, point->x, 0.0f, point->z, 1.0f);
    func_L03_155930(moby, navigate, &pos);
}

/* Stands still for a while before the next move. */
static __inline__ void StartWait(ArenaMeleeEtiquette *self, EtiquetteState *state)
{
    state->timer = self->config->delay * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
    if (self->config->randomDelay) {
        state->timer += RandomUpTo(self->config->extraDelay);
    }
    state->mode = MODE_WAIT;
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->waitAnim, 0, 1, 0.0f);
}

void Update__19ArenaMeleeEtiquettef(ArenaMeleeEtiquette *self, float dt)
{
    ArenaStateMachine *machine = self->machine;
    EtiquetteState *state = machine->state;
    Moby *moby = machine->moby;
    SlowMotion *slowMotion = &machine->slowMotion;
    MobyMover *mover = (MobyMover *)machine->mover;

    state->chase = EnemyController_UpdateChase__FP4MobyUi(self->controller, self->enemy);
    switch (state->chase) {
    case 1:
        if (state->mode == MODE_WAIT) {
            state->mode = MODE_CHASE;
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->chaseAnim, 0, 1, 0.0f);
        }
        break;
    case 3:
        if (state->mode == MODE_CHASE) {
            StartWait(self, state);
        }
        break;
    case 2:
        state->mode = MODE_ATTACK;
        break;
    }

    if (state->mode == MODE_CHASE) {
        SetNavigatePos(moby, self->navigate, &self->navigate->pos);
        Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
            &state->speed, moby, self->navigate, self->config->navigateParams, self->config->navSpring,
            slowMotion, mover);
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->breakRadius, self->config->breakRadius, 0);
        if (!CanAttack(GetEnemy(self->controller->enemies, self->enemy))) {
            Update__13ArenaBehaviorf(self, dt);
            return;
        }
        state->mode = MODE_ATTACK;
    }

    {
        VEC3 dir;

        Sub3(&dir, ENEMYTARGET_GetTargetPos__FUi(0), (VEC3 *)&moby->pos);
        Normalize(&dir);
        if (dir.x * moby->forward.x + dir.z * moby->forward.z < self->config->facing) {
            {
                SpringParams spring;

                func_L03_155980(&self->config->navigateParams->turn, slowMotion, &spring);
                GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(
                    moby, &state->angle, &state->angleSpeed, &dir, &spring);
            }
        }

        if (state->mode == MODE_ATTACK) {
            CalculateNextAttack__19ArenaMeleeEtiquette(self);
            if (self->attack == 0) {
                state->mode = MODE_CHASE;
            }
        } else if (state->mode == MODE_WAIT) {
            state->timer -= ScaleTime(slowMotion, dt);
            if (state->timer <= 0.0f) {
                float chance = Random();

                if (self->config->tauntAnim != 0 && chance <= self->config->tauntChance) {
                    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->tauntAnim, 0, 1, 0.0f);
                    state->mode = MODE_TAUNT;
                } else {
                    state->timer = RandomRange(self->config->minStrafe, self->config->maxStrafe);
                    if (state->lastStrafe == MODE_STRAFE_LEFT) {
                        Flatten(&state->direction, &moby->right);
                        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->rightAnim, 0, 1, 0.0f);
                        state->mode = MODE_STRAFE_RIGHT;
                        state->lastStrafe = MODE_STRAFE_RIGHT;
                    } else {
                        FlattenNegated(&state->direction, &moby->right);
                        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->leftAnim, 0, 1, 0.0f);
                        state->mode = MODE_STRAFE_LEFT;
                        state->lastStrafe = MODE_STRAFE_LEFT;
                    }
                    AddFlat(&state->target, &moby->pos, &state->direction);
                    SetNavigatePos(moby, self->navigate, &state->target);
                }
            }
        } else if (state->mode == MODE_TAUNT) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                StartWait(self, state);
            }
        } else {
            if (state->mode == MODE_STRAFE_RIGHT) {
                Flatten(&state->direction, &moby->right);
            } else {
                FlattenNegated(&state->direction, &moby->right);
            }
            AddFlat(&state->target, &moby->pos, &state->direction);
            SetNavigatePos(moby, self->navigate, &state->target);
            func_L03_155D58(&state->speed, moby, self->navigate, &state->direction,
                self->config->navigateParams, self->config->navSpring, slowMotion, mover);
            state->timer -= ScaleTime(slowMotion, dt);
            if (state->timer <= 0.0f) {
                StartWait(self, state);
            }
        }
    }
    Update__13ArenaBehaviorf(self, dt);
}
