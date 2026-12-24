/* Update__10ArenaSwarmf -- 764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the swarm behaviour: walks to the goal point while the chase is on its way, turns
 * towards the player when it has arrived, and ends once the enemy may attack.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct AnimData AnimData;
typedef struct NavSpring NavSpring;

typedef struct SpringParams {
    float value[4];
} SpringParams;

typedef struct Navigate {
    float x, z;                     /* 0x00 */
} Navigate;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turn;              /* 0x0C */
} NavigateParams;

typedef struct SlowMotion {
    char pad_00[0x14];
} SlowMotion;

typedef struct MobyMover {
    int unk_00;
} MobyMover;

typedef struct SwarmData {
    float speed;                    /* 0x00 */
    int finished;                   /* 0x04 */
    float turnAngle;                /* 0x08 */
    float turnSpeed;                /* 0x0C */
    const AnimData *anim;           /* 0x10 */
    int chaseState;                 /* 0x14 */
} SwarmData;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    SwarmData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
    SlowMotion slowMotion;          /* 0x14 */
    MobyMover mover;                /* 0x28 */
} ArenaStateMachine;

typedef struct SwarmConfig {
    const AnimData *walkAnim;       /* 0x00 */
    const AnimData *turnAnim;       /* 0x04 */
    const AnimData *idleAnim;       /* 0x08 */
    float breakRadius;              /* 0x0C */
    float facingCosine;             /* 0x10 */
    const NavigateParams *navigate; /* 0x14 */
    const NavSpring *spring;        /* 0x18 */
} SwarmConfig;

struct State;

typedef struct StateVtable {
    char pad_00[0x10];
    short canActivateOffset;        /* 0x10 */
    short pad_12;
    int (*canActivate)(void *self); /* 0x14 */
} StateVtable;

typedef struct State {
    int unk_00;
    int unk_04;
    const StateVtable *vtable;      /* 0x08 */
} State;

typedef struct ArenaSwarm {
    int unk_00;
    ArenaStateMachine *machine;     /* 0x04 */
    char pad_08[0x8];
    const SwarmConfig *config;      /* 0x10 */
    Navigate *navigate;             /* 0x14 */
    Moby *controller;               /* 0x18 */
    unsigned int index;             /* 0x1C */
    State *attack;                  /* 0x20 */
} ArenaSwarm;

extern float sqrtf(float x);
extern int EnemyController_UpdateChase__FP4MobyUi(Moby *moby, unsigned int index);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaSwarm *self, const AnimData *anim, int restart, int loop, float time);
extern void func_L03_155930(Moby *moby, Navigate *navigate, const VEC4 *point);
extern int Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(float *speed, Moby *moby, Navigate *navigate, const NavigateParams *params, const NavSpring *spring, const SlowMotion *slowMotion, MobyMover *mover);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void func_L03_155980(const SpringParams *params, const SlowMotion *slowMotion, SpringParams *out);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *moby, float *angle, float *speed, const VEC3 *direction, const SpringParams *spring);
extern void Update__13ArenaBehaviorf(ArenaSwarm *self, float deltaTime);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void PlayAnim(ArenaSwarm *self, SwarmData *data, const AnimData *anim)
{
    if (data->anim != anim) {
        data->anim = anim;
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, anim, 0, 1, 0.0f);
    }
}

static __inline__ void Set(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void WalkToGoal(ArenaSwarm *self, SwarmData *data, Moby *moby, const SlowMotion *slowMotion, MobyMover *mover)
{
    VEC4 point;

    Set(&point, self->navigate->x, 0.0f, self->navigate->z, 1.0f);
    func_L03_155930(moby, self->navigate, &point);
    Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
        &data->speed, moby, self->navigate, self->config->navigate, self->config->spring, slowMotion, mover);
    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->breakRadius, self->config->breakRadius, 0);
}

void Update__10ArenaSwarmf(ArenaSwarm *self, float deltaTime)
{
    ArenaStateMachine *machine = self->machine;
    SwarmData *data = machine->data;
    Moby *moby = machine->moby;
    SlowMotion *slowMotion = &machine->slowMotion;
    MobyMover *mover = &machine->mover;
    int chaseState = EnemyController_UpdateChase__FP4MobyUi(self->controller, self->index);

    data->chaseState = chaseState;
    switch (chaseState) {
    case 1:
        PlayAnim(self, data, self->config->walkAnim);
        WalkToGoal(self, data, moby, slowMotion, mover);
        break;
    case 2:
    case 3: {
        VEC3 direction;

        Subtract(&direction, ENEMYTARGET_GetTargetPos__FUi(0), &moby->matrix.pos);
        Normalize(&direction);
        if (direction.x * moby->matrix.forward.x + direction.z * moby->matrix.forward.z < self->config->facingCosine) {
            SpringParams spring;

            PlayAnim(self, data, self->config->turnAnim);
            func_L03_155980(&self->config->navigate->turn, slowMotion, &spring);
            GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &data->turnAngle, &data->turnSpeed, &direction, &spring);
        } else if (data->chaseState == 2 && self->attack->vtable->canActivate((char *)self->attack + self->attack->vtable->canActivateOffset)) {
            data->finished = 1;
        } else {
            PlayAnim(self, data, self->config->idleAnim);
        }
        break;
    }
    }
    Update__13ArenaBehaviorf(self, deltaTime);
}
