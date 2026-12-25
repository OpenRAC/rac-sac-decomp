/* Update__16BoltThief_Attackf -- 576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the thief towards its target, starts a new volley when its ranged attack
 * slot is ready and the target lies in front, and strafes when the slot asks for it.
 * The height difference to the target is computed and then replaced by zero.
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

typedef struct RangedSlot {
    char pad_00[0x1A];
    unsigned short flags;       /* 0x1A */
    char pad_1C[0x4];
} RangedSlot;

/* The part of the enemy controller's moby that is used here. */
typedef struct EnemyController {
    char pad_00[0x58];
    RangedSlot *slots;          /* 0x58 */
} EnemyController;

typedef struct BoltThiefParams {
    char pad_00[0x34];          /* begins with the Navigate object */
    EnemyController *controller; /* 0x34 */
} BoltThiefParams;

typedef struct BoltThiefState {
    char pad_00[0x3C];
    unsigned char slot;         /* 0x3C */
    char pad_3D[0x87];
    int unk_C4;                 /* 0xC4 */
    char pad_C8[0x2];
    unsigned char unk_CA;       /* 0xCA */
} BoltThiefState;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x14];
    BoltThiefParams *params;    /* 0x54 */
    BoltThiefState *state;      /* 0x58 */
} Moby;

typedef struct AttackData {
    float strafe[2];            /* 0x00 */
    float turnSpeed;            /* 0x08 */
    float turnAngle;            /* 0x0C */
    unsigned char shots;        /* 0x10 */
} AttackData;

typedef struct StateMachine {
    char pad_00[0xC];
    AttackData *data;              /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_Attack {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    int unk_08;
    float timer;                /* 0x0C */
} BoltThief_Attack;

extern char D_L16_002B783C[];
extern char D_L16_002B7830[];
extern float D_L16_003B9078;

extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int target);
extern float sqrtf(float x);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *matrix, float *speed, float *angle,
                                                                      const VEC3 *dir, const void *spring);
extern int EnemyController_UpdateRanged__FP4MobyUi(EnemyController *controller, unsigned int slot);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(BoltThiefParams *navigate, VEC4 *pos,
                                                                                float *strafe, const void *params,
                                                                                unsigned int flags);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC4 *pos, float radius, unsigned int flags);
extern void BoltThief_Moved__FP4Moby(Moby *moby);
extern void BoltThief_UpdateStrafeAnimations__FP4MobyP4VEC2b(Moby *moby, float *strafe, int firing);

static __inline__ void Direction(VEC3 *out, const VEC3 *to, const VEC4 *from)
{
    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
}

static __inline__ int Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-7f) {
        return 0;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return 1;
}

static __inline__ RangedSlot *GetSlot(EnemyController *controller, unsigned int index)
{
    return &controller->slots[index];
}

static __inline__ int IsReady(const RangedSlot *slot)
{
    int flags = slot->flags;

    return (flags >> 6) & 1;
}

void Update__16BoltThief_Attackf(BoltThief_Attack *self, float dt)
{
    Moby *moby = self->machine->moby;
    AttackData *data = self->machine->data;
    BoltThiefParams *params = moby->params;
    BoltThiefState *state = moby->state;
    int firing;
    VEC3 dir;

    Direction(&dir, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
    dir.y = 0.0f;
    Normalize(&dir);
    GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &data->turnSpeed, &data->turnAngle, &dir,
                                                              D_L16_002B783C);
    firing = 0;
    if (self->timer <= 0.0f && IsReady(GetSlot(params->controller, state->slot))
        && dir.x * moby->forward.x + dir.z * moby->forward.z >= D_L16_003B9078) {
        firing = 1;
    }
    if (firing) {
        self->timer = 1.0f;
    }
    if (EnemyController_UpdateRanged__FP4MobyUi(params->controller, state->slot) == 1) {
        if (!state->unk_CA) {
            Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(params, &moby->pos, data->strafe,
                                                                                 D_L16_002B7830, 0);
        }
        GU_DamageBreakables__FPC4VEC3fUi(&moby->pos, 0.75f, 0);
        BoltThief_Moved__FP4Moby(moby);
    }
    BoltThief_UpdateStrafeAnimations__FP4MobyP4VEC2b(moby, data->strafe, firing);
    state->unk_C4 = 2;
}
