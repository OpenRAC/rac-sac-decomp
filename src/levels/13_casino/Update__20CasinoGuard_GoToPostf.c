/* Update__20CasinoGuard_GoToPostf -- 992 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the guard to its post, then turns it to face the post heading with
 * a smoothed direction, and hands control back to the default state once it
 * is aligned.
 *
 * The height of the copied post heading is stored and then replaced by zero before it
 * is read; the original code performs both stores.
 *
 * Adapted from rac-sac-decomp src/levels/01_museum/Update__20SensorDogState_Lungef.c.
 */

typedef struct VEC3 {
    float x;            /* 0x00 */
    float y;            /* 0x04 */
    float z;            /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;            /* 0x00 */
    float y;            /* 0x04 */
    float z;            /* 0x08 */
    float w;            /* 0x0C */
} VEC4;

typedef struct Navigate Navigate;
typedef struct StateMachine StateMachine;
typedef struct State State;
typedef struct NavigateParams NavigateParams;

typedef struct GuardData {
    char pad_00[0x58];
    VEC4 cur;           /* 0x58 */
    VEC4 dir;           /* 0x68 */
    VEC3 vel;           /* 0x78 */
    char pad_84[4];
    float accel;        /* 0x88 */
    float decel;        /* 0x8C */
    float maxSpeed;     /* 0x90 */
    char pad_94[0x24];
    VEC4 target;        /* 0xB8 */
    VEC3 targetPos;     /* 0xC8 */
    char pad_D4[0x10];
    char machine[1];    /* 0xE4 */
} GuardData;

typedef struct Moby {
    VEC4 right;         /* 0x00 */
    VEC4 up;            /* 0x10 */
    VEC4 dir;           /* 0x20 */
    char pad_30[0x24];
    Navigate *nav;      /* 0x54 */
    GuardData *data;    /* 0x58 */
} Moby;

typedef struct GoToPostOwner {
    char pad_00[0xC];
    unsigned char *phase; /* 0x0C */
    Moby *moby;         /* 0x10 */
} GoToPostOwner;

typedef struct GoToPostConfig {
    char pad_00[4];
    unsigned int anim;  /* 0x04 */
    const NavigateParams *params; /* 0x08 */
} GoToPostConfig;

typedef struct CasinoGuard_GoToPost {
    char pad_00[4];
    GoToPostOwner *owner; /* 0x04 */
    char pad_08[4];
    GoToPostConfig *config; /* 0x0C */
} CasinoGuard_GoToPost;

extern float G_yClampDist;
extern float sqrtf(float x);
extern float fabsf(float x);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *nav, const VEC3 *pos, int snap);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *nav, Moby *moby, const NavigateParams *params, unsigned int flags, float dist);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float c);
extern void GU_AccelDescel2__FPffT0fff(float *cur, float target, float *vel, float accel, float decel, float maxSpeed);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *sm);
extern void SetActiveState__12StateMachineP5State(StateMachine *sm, State *state);

static __inline__ void Copy4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Normalize(VEC4 *out, const VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367432e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

static __inline__ void NormalizeOr(VEC4 *v, const VEC4 *fallback)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367432e-07f) {
        Copy(v, fallback);
    } else {
        inv = 1.0f / sqrtf(len2);
        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void AccelDescelVec(VEC4 *cur, const VEC4 *target, VEC3 *vel, float accel, float decel, float maxSpeed)
{
    GU_AccelDescel2__FPffT0fff(&cur->x, target->x, &vel->x, accel, decel, maxSpeed);
    GU_AccelDescel2__FPffT0fff(&cur->y, target->y, &vel->y, accel, decel, maxSpeed);
    GU_AccelDescel2__FPffT0fff(&cur->z, target->z, &vel->z, accel, decel, maxSpeed);
}

/* Whether two level unit vectors point the same way. */
static __inline__ int IsAligned(const VEC4 *a, const VEC4 *b)
{
    return fabsf(a->x * b->x + a->z * b->z - 1.0f) <= 1.0e-05f;
}

void Update__20CasinoGuard_GoToPostf(CasinoGuard_GoToPost *self, float dt)
{
    unsigned char *phase = self->owner->phase;
    Moby *moby = self->owner->moby;
    Navigate *nav = moby->nav;
    GuardData *data = moby->data;

    switch (*phase) {
    case 0: {
        int arrived;

        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(nav, &data->targetPos, 1);
        arrived = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(nav, moby, self->config->params, 0, G_yClampDist);
        MOBY_Moved__FP4Moby(moby);
        if (arrived == 0) {
            Copy4(&data->cur, &moby->dir);
            *phase = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
        }
        break;
    }
    case 1: {
        unsigned char done;

        Copy4(&data->dir, &data->target);
        data->dir.y = 0.0f;
        NormalizeOr(&data->dir, &moby->dir);
        AccelDescelVec(&data->cur, &data->dir, &data->vel, data->accel, data->decel, data->maxSpeed);
        Normalize(&moby->dir, &data->cur);
        Cross(&moby->right, &moby->up, &moby->dir);
        done = IsAligned(&moby->dir, &data->target);
        if (done) {
            SetActiveState__12StateMachineP5State((StateMachine *)data->machine,
                                                  GetDesiredStateDefault__12StateMachine((StateMachine *)self->owner));
        }
        break;
    }
    }
}
