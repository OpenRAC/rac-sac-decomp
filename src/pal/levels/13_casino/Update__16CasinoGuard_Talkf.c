/* Update__16CasinoGuard_Talkf -- 1820 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the talk state of the casino guard: turns the guard smoothly towards its partner while the
 * talk animation starts, and at the end of the talk back to the heading it had before. The pose
 * of the guard changes at a fixed moment of both animations.
 *
 * The height of the wanted direction, towards the partner or the saved one, is stored and then
 * replaced by zero before it is read, as in the retail code. Phase 1 has an empty case of its own,
 * which the retail code tests for.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/Update__15GemGuard_Patrolf.c.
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

/* A truth value returned by value. */
typedef struct Bool {
    unsigned char value;
} Bool;

typedef struct GuardData {
    char pad_00[0x58];
    VEC4 cur;           /* 0x58 */
    VEC4 dir;           /* 0x68 */
    VEC3 vel;           /* 0x78 */
    char pad_84[4];
    float accel;        /* 0x88 */
    float decel;        /* 0x8C */
    float maxSpeed;     /* 0x90 */
} GuardData;

typedef struct Moby {
    VEC4 right;         /* 0x00 */
    VEC4 up;            /* 0x10 */
    VEC4 dir;           /* 0x20 */
    VEC4 pos;           /* 0x30 */
    char pad_40[0x18];
    GuardData *data;    /* 0x58 */
    char pad_5C[0x18];
    short pose;         /* 0x74 */
} Moby;

typedef struct TalkTransient {
    unsigned char phase; /* 0x00 */
    char pad_01[3];
    VEC4 savedDir;      /* 0x04 */
} TalkTransient;

typedef struct TalkConfig {
    unsigned int startAnim; /* 0x00 */
    unsigned int talkAnim;  /* 0x04 */
} TalkConfig;

typedef struct StateMachine {
    char pad_00[0xC];
    TalkTransient *transient; /* 0x0C */
    Moby *moby;         /* 0x10 */
} StateMachine;

typedef struct CasinoGuard_Talk {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
    char pad_08[4];
    const TalkConfig *config; /* 0x0C */
    Moby *partner;      /* 0x10 */
    unsigned char done; /* 0x14 */
} CasinoGuard_Talk;

extern float sqrtf(float x);
extern float fabsf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float c);
extern void GU_AccelDescel2__FPffT0fff(float *cur, float target, float *vel, float accel, float decel, float maxSpeed);

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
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

static __inline__ float DotFlat(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ Bool IsNear(float a, float b, float epsilon)
{
    Bool result;

    result.value = fabsf(a - b) <= epsilon;
    return result;
}

/* Turns the guard one step towards the wanted direction. */
static __inline__ void Turn(Moby *moby, GuardData *data)
{
    data->dir.y = 0.0f;
    NormalizeOr(&data->dir, &moby->dir);
    AccelDescelVec(&data->cur, &data->dir, &data->vel, data->accel, data->decel, data->maxSpeed);
    Normalize(&moby->dir, &data->cur);
    Cross(&moby->right, &moby->up, &moby->dir);
}

void Update__16CasinoGuard_Talkf(CasinoGuard_Talk *self, float dt)
{
    TalkTransient *transient = self->machine->transient;
    Moby *moby = self->machine->moby;
    GuardData *data = moby->data;

    switch (transient->phase) {
    case 0: {
        float time;

        if (self->partner != 0) {
            Sub(&data->dir, &self->partner->pos, &moby->pos);
            Turn(moby, data);
        }
        time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
        if (time >= 11.0f * (1.0f / 25.0f) - 0.001f && time <= 11.0f * (1.0f / 25.0f) + 0.001f)
            moby->pose = 2;
        if (MOBY_GetMobyAnim__FPC4Moby(moby) == self->config->startAnim && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->talkAnim, 0.125f, 0, 1, 0.0f);
            if (self->partner == 0)
                transient->phase = 1;
        } else if (MOBY_GetMobyAnim__FPC4Moby(moby) == self->config->talkAnim) {
            if (IsNear(DotFlat(&moby->dir, &data->dir), 1.0f, 0.00001f).value)
                transient->phase = 1;
        }
        break;
    }
    case 1:
        break;
    case 2: {
        float time;

        if (self->partner != 0) {
            Copy(&data->dir, &transient->savedDir);
            Turn(moby, data);
        }
        time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
        if (time >= 17.0f * (1.0f / 25.0f) - 0.001f && time <= 17.0f * (1.0f / 25.0f) + 0.001f)
            moby->pose = 0;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            do {
                if (self->partner == 0 || IsNear(DotFlat(&moby->dir, &data->dir), 1.0f, 0.00001f).value)
                    self->done = 1;
            } while (0);
        }
        break;
    }
    }
}
