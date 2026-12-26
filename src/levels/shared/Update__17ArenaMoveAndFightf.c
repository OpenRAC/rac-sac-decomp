/* Update__17ArenaMoveAndFightf -- 912 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an arena enemy towards its place in the fight; once there it turns to
 * the player and holds its attack stance.
 *
 * Orders 2 and 3 have separate branches that play the same idle animation; the
 * retail code does the same.
 */

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} Moby;

typedef struct AnimData AnimData;

typedef struct SpringParams {
    float unk_00;
    float unk_04;
    float unk_08;
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turnSpring;    /* 0x0C */
} NavigateParams;

typedef struct Navigate {
    VEC2 target;                /* 0x00 */
} Navigate;

typedef struct SlowMotion {
    char pad_00[0x14];
} SlowMotion;

typedef struct FightData {
    const AnimData *anim;       /* 0x00 */
    float fallSpeed;            /* 0x04 */
    float turnSpeed;            /* 0x08 */
    float turnAngle;            /* 0x0C */
    unsigned char facing;       /* 0x10 */
} FightData;

typedef struct ArenaBehavior {
    char pad_00[0xC];
    FightData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
    SlowMotion slowMotion;      /* 0x14 */
    char mover[4];              /* 0x28 */
} ArenaBehavior;

typedef struct FightConfig {
    const AnimData *moveAnim;   /* 0x00 */
    const AnimData *turnAnim;   /* 0x04 */
    const AnimData *idleAnim;   /* 0x08 */
    float breakRadius;          /* 0x0C */
    int unk_10;
    const NavigateParams *navParams;    /* 0x14 */
    const void *navSpring;      /* 0x18 */
    float facingDot;            /* 0x1C */
} FightConfig;

typedef struct AttackSlot {
    char pad_00[8];
    unsigned char needsAim;     /* 0x08 */
} AttackSlot;

typedef struct ArenaMoveAndFight {
    int unk_00;
    ArenaBehavior *behavior;    /* 0x04 */
    char pad_08[8];
    const FightConfig *config;  /* 0x10 */
    Navigate *navigate;         /* 0x14 */
    Moby *controller;           /* 0x18 */
    unsigned int controllerSlot;        /* 0x1C */
    char pad_20[8];
    int attackChosen;           /* 0x28 */
    AttackSlot *attack;         /* 0x2C */
} ArenaMoveAndFight;

extern void CalculateNextAttack__17ArenaMoveAndFight(ArenaMoveAndFight *self);
extern int EnemyController_UpdateRanged__FP4MobyUi(Moby *controller, unsigned int slot);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaMoveAndFight *self, const AnimData *anim, int restart, int loop, float time);
extern void Update__13ArenaBehaviorf(ArenaMoveAndFight *self, float elapsed);
extern void func_L03_155930(Moby *moby, Navigate *navigate, VEC4 *pos);
extern int Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
    float *fallSpeed, Moby *moby, Navigate *navigate, const NavigateParams *params, const void *spring, const SlowMotion *slowMotion, void *mover);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void func_L03_155980(const SpringParams *params, const SlowMotion *slowMotion, SpringParams *out);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *moby, float *speed, float *angle, const VEC3 *direction, const SpringParams *params);
extern float sqrtf(float x);

static __inline__ void PlayAnim(ArenaMoveAndFight *self, FightData *data, const AnimData *anim)
{
    if (data->anim != anim) {
        data->anim = anim;
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, anim, 0, 1, 0.0f);
    }
}

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSquared < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(lengthSquared);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void SetVec4(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

/* Makes a point of the ground plane the target of the navigation. */
static __inline__ void SetTarget(Moby *moby, Navigate *navigate, const VEC2 *point)
{
    VEC4 pos;

    SetVec4(&pos, point->x, 0.0f, point->z, 1.0f);
    func_L03_155930(moby, navigate, &pos);
}

void Update__17ArenaMoveAndFightf(ArenaMoveAndFight *self, float elapsed)
{
    Moby *moby = self->behavior->moby;
    SlowMotion *slowMotion = &self->behavior->slowMotion;
    void *mover = self->behavior->mover;
    FightData *data = self->behavior->data;
    int order;

    if (self->attackChosen == 0)
        CalculateNextAttack__17ArenaMoveAndFight(self);

    order = EnemyController_UpdateRanged__FP4MobyUi(self->controller, self->controllerSlot);
    switch (order) {
    case 1:
        PlayAnim(self, data, self->config->moveAnim);
        SetTarget(moby, self->navigate, &self->navigate->target);
        Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
            &data->fallSpeed, moby, self->navigate, self->config->navParams, self->config->navSpring, slowMotion, mover);
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->breakRadius, self->config->breakRadius, 0);
        data->facing = 0;
        break;
    case 2:
    case 3:
        {
            VEC3 toTarget;

            SubVec3(&toTarget, ENEMYTARGET_GetTargetPos__FUi(0), (VEC3 *)&moby->pos);
            Normalize(&toTarget);
            if (data->facing) {
                if (toTarget.x * moby->forward.x + toTarget.z * moby->forward.z < self->config->facingDot + (1.0f - self->config->facingDot) * -15.0f)
                    data->facing = 0;
            }
            if ((self->attack == 0 || self->attack->needsAim) && !data->facing) {
                SpringParams spring;

                PlayAnim(self, data, self->config->turnAnim);
                func_L03_155980(&self->config->navParams->turnSpring, slowMotion, &spring);
                GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &data->turnSpeed, &data->turnAngle, &toTarget, &spring);
                if (toTarget.x * moby->forward.x + toTarget.z * moby->forward.z >= self->config->facingDot)
                    data->facing = 1;
            } else if (order == 2) {
                PlayAnim(self, data, self->config->idleAnim);
            } else {
                PlayAnim(self, data, self->config->idleAnim);
            }
        }
        break;
    }
    Update__13ArenaBehaviorf(self, elapsed);
}
