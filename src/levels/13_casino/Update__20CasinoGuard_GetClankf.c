/* Update__20CasinoGuard_GetClankf -- 1028 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the state in which a casino guard fetches Clank: walks up to him, and once
 * the guard is close enough reaches for him while turning smoothly towards him.
 *
 * The height of the wanted direction is stored and then replaced by zero before it
 * is read, as in the retail code.
 *
 * When a direction is too short, Normalize takes another one. The second call gives it
 * the direction that is already there, so that copy does nothing and the compiler
 * removes it. The retail code shows it only in the choice of two registers, which counts
 * the uses of the old direction.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct Navigate Navigate;
typedef struct NavigateParams NavigateParams;

typedef struct GuardState {
    char pad_00[0x58];
    VEC4 cur;                   /* 0x58 */
    VEC4 dir;                   /* 0x68 */
    VEC3 vel;                   /* 0x78 */
    char pad_84[4];
    float accel;                /* 0x88 */
    float decel;                /* 0x8C */
    float maxSpeed;             /* 0x90 */
} GuardState;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 dir;                   /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x14];
    Navigate *navigate;         /* 0x54 */
    GuardState *state;          /* 0x58 */
} Moby;

typedef struct GetClankData {
    unsigned char inRange;      /* 0x00 */
} GetClankData;

typedef struct Brain {
    char pad_00[0xC];
    GetClankData *data;         /* 0x0C */
    Moby *moby;                 /* 0x10 */
} Brain;

typedef struct CasinoGuard_GetClankConfig {
    unsigned int walkAnim;      /* 0x00 */
    unsigned int getAnim;       /* 0x04 */
    float range;                /* 0x08 */
    const NavigateParams *params; /* 0x0C */
} CasinoGuard_GetClankConfig;

typedef struct CasinoGuard_GetClank {
    void *next;                 /* 0x00 */
    Brain *brain;               /* 0x04 */
    const void *vtable;         /* 0x08 */
    const CasinoGuard_GetClankConfig *config; /* 0x0C */
} CasinoGuard_GetClank;

extern float G_yClampDist;
extern float sqrtf(float x);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void GU_AccelDescel2__FPffT0fff(float *cur, float target, float *vel, float accel, float decel, float maxSpeed);

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SubtractScaled(VEC3 *v, const VEC4 *dir, float amount)
{
    v->x -= dir->x * amount;
    v->y -= dir->y * amount;
    v->z -= dir->z * amount;
}

static __inline__ float DistanceSquaredXZ(const VEC4 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ float LengthSq(const VEC4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

/* Takes another direction when the vector is too short. */
static __inline__ void Normalize(VEC4 *out, const VEC4 *v, const VEC4 *fallback)
{
    float lengthSq = LengthSq(v);

    if (lengthSq < 9.5367431640625e-07f) {
        Copy(out, fallback);
        return;
    }
    Scale(out, v, 1.0f / sqrtf(lengthSq));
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

/* Turns the guard one step towards the wanted direction. */
static __inline__ void Turn(Moby *moby, GuardState *state)
{
    state->dir.y = 0.0f;
    Normalize(&state->dir, &state->dir, &moby->dir);
    AccelDescelVec(&state->cur, &state->dir, &state->vel, state->accel, state->decel, state->maxSpeed);
    Normalize(&moby->dir, &state->cur, &moby->dir);
    Cross(&moby->right, &moby->up, &moby->dir);
}

void Update__20CasinoGuard_GetClankf(CasinoGuard_GetClank *self, float dt)
{
    GetClankData *data = self->brain->data;
    Moby *moby = self->brain->moby;
    Navigate *navigate = moby->navigate;
    GuardState *state = moby->state;

    switch (data->inRange) {
    case 0: {
        VEC3 pos;

        Copy3(&pos, ENEMYTARGET_GetTargetPos__FUi(0));
        SubtractScaled(&pos, &moby->dir, self->config->range);
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &pos, 1);
        Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, self->config->params, 0, G_yClampDist);
        MOBY_Moved__FP4Moby(moby);
        if (DistanceSquaredXZ(&moby->pos, &pos) <= self->config->range * self->config->range) {
            Copy4(&state->cur, &moby->dir);
            data->inRange = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->getAnim, 0.125f, 0, 1, 0.0f);
        }
        break;
    }
    case 1:
        Sub(&state->dir, ENEMYTARGET_GetTargetPos__FUi(0), &moby->pos);
        Turn(moby, state);
        break;
    }
}
