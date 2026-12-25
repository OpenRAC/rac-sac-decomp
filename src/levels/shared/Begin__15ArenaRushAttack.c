/* Begin__15ArenaRushAttack -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the rush: clears its data, plays the turning, wind-up or running
 * animation and navigates to the target, at most the maximum distance away.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate Navigate;
typedef struct AnimData AnimData;

typedef struct SpringParams {
    float unk_00;
    float unk_04;
    float unk_08;
} SpringParams;

typedef struct SlowMotion {
    char pad_00[0x14];
} SlowMotion;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turnSpring;        /* 0x0C */
} NavigateParams;

typedef struct EnemyData {
    char pad_00[0x20];
    unsigned int statsId;           /* 0x20 */
    char pad_24[0x10];
} EnemyData;

typedef struct MobyType {
    int unk_00;
    EnemyData *forms;               /* 0x04 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct RushData {
    VEC4 target;                    /* 0x00 */
    float fallSpeed;                /* 0x10 */
    int moving;                     /* 0x14 */
    float turnSpeed;                /* 0x18 */
    float turnAngle;                /* 0x1C */
    float bestDistance;             /* 0x20 */
    unsigned char phase;            /* 0x24 */
    unsigned char facing;           /* 0x25 */
    unsigned char unk_26;
} RushData;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    RushData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
    SlowMotion slowMotion;          /* 0x14 */
} ArenaStateMachine;

typedef struct ArenaRushAttackConfig {
    const AnimData *windUpAnim;     /* 0x00 */
    const AnimData *rushAnim;       /* 0x04 */
    char pad_08[0x8];
    const AnimData *turnAnim;       /* 0x10 */
    float reach;                    /* 0x14, squared when there is no hit radius */
    float hitRadius;                /* 0x18 */
    float hitHeight;                /* 0x1C */
    unsigned int attackId;          /* 0x20 */
    const NavigateParams *navParams;/* 0x24 */
} ArenaRushAttackConfig;

typedef struct ArenaRushAttackParams {
    float minDistance;              /* 0x00 */
    float maxDistance;              /* 0x04 */
    char pad_08[0x4];
    float delay;                    /* 0x0C */
    float facingDot;                /* 0x10 */
    char pad_14[0x4];
    unsigned char unk_18;
    char pad_19[0x1];
    unsigned char turnFirst;        /* 0x1A */
} ArenaRushAttackParams;

typedef struct ArenaRushAttack {
    int unk_00;
    ArenaStateMachine *machine;     /* 0x04 */
    char pad_08[0x4];
    unsigned char unk_0C;
    const ArenaRushAttackConfig *config;    /* 0x10 */
    const ArenaRushAttackParams *params;    /* 0x14 */
    Navigate *navigate;             /* 0x18 */
    float remaining;                /* 0x1C */
    void *nextState;                /* 0x20 */
} ArenaRushAttack;

extern const AnimData g_AnimData_None;

extern float sqrtf(float x);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaRushAttack *self, const AnimData *anim, int restart, int loop, float time);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void func_L03_155930(Moby *moby, Navigate *navigate, const VEC4 *pos);

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Normalizes a vector and returns the length it had. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
    return length;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

/* Returns how far a length exceeds its limit, as a negative number, or zero. */
static __inline__ float GetExcess(const float *limit, float length)
{
    float none = 0.0f;
    float excess = *limit - length;

    return *Min(&none, &excess);
}

static __inline__ void AddScaled(VEC4 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

void Begin__15ArenaRushAttack(ArenaRushAttack *self)
{
    RushData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    VEC3 toTarget;
    float length;

    data->fallSpeed = 0.0f;
    data->moving = 0;
    data->facing = 0;
    data->turnSpeed = data->turnAngle = 0.0f;
    data->unk_26 = self->params->unk_18;
    if (self->params->turnFirst) {
        if (self->config->turnAnim != &g_AnimData_None)
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->turnAnim, 0, 1, 0.0f);
        data->phase = 0;
    } else if (self->config->windUpAnim != &g_AnimData_None) {
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->windUpAnim, 0, 1, 0.0f);
        data->phase = 1;
    } else {
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->rushAnim, 0, 1, 0.0f);
        data->phase = 2;
    }

    SetPoint(&data->target, ENEMYTARGET_GetTargetPos__FUi(0));
    Subtract(&toTarget, &data->target, &moby->pos);
    length = Normalize(&toTarget);
    AddScaled(&data->target, &toTarget, GetExcess(&self->params->maxDistance, length));
    func_L03_155930(moby, self->navigate, &data->target);
    data->bestDistance = 1.0e30f;
}
