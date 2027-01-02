/* Update__15GemGuard_Patrolf -- 2004 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the guard's patrol: follows the path towards the next point, turns to
 * the partner when they meet, and turns back before walking on.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct CurvePoint {
    VEC3 pos; /* 0x00 */
    int hit;  /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int unk_00;         /* 0x00 */
    CurvePoint *points; /* 0x04 */
} Curve;

typedef struct GuardTurn {
    VEC4 dir;       /* 0x00 */
    VEC4 target;    /* 0x10 */
    VEC4 velocity;  /* 0x20 */
    float accel;    /* 0x30 */
    float decel;    /* 0x34 */
    float maxSpeed; /* 0x38 */
} GuardTurn;

typedef struct GuardState {
    char pad_00[0x34];
    GuardTurn turn; /* 0x34 */
} GuardState;

typedef struct Moby {
    VEC4 right;               /* 0x00 */
    VEC4 up;                  /* 0x10 */
    VEC4 forward;             /* 0x20 */
    VEC4 pos;                 /* 0x30 */
    char pad_40[0x18];
    GuardState *state;        /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags; /* 0x74 */
} Moby;

typedef struct PathFollow {
    VEC4 pos;            /* 0x00 */
    unsigned char point; /* 0x10 */
} PathFollow;

typedef struct PatrolOwner {
    char pad_00[0xC];
    PathFollow *follow; /* 0x0C */
    Moby *moby;         /* 0x10 */
} PatrolOwner;

typedef struct PatrolParams {
    unsigned int anim; /* 0x00 */
    int unk_04;        /* 0x04 */
    float catchUpDist; /* 0x08 */
    float speed;       /* 0x0C */
} PatrolParams;

typedef struct VirtualEntry {
    short delta;       /* 0x00 */
    short index;       /* 0x02 */
    void (*fn)(void *);/* 0x04 */
} VirtualEntry;

typedef struct GemGuard_Patrol {
    int unk_00;           /* 0x00 */
    PatrolOwner *owner;   /* 0x04 */
    VirtualEntry *vtable; /* 0x08 */
    PatrolParams *params; /* 0x0C */
    Curve *path;          /* 0x10 */
    char pad_14[0x10];
    unsigned char mode;   /* 0x24 */
    char pad_25[0x7];
    Moby *partner;        /* 0x2C */
    VEC4 oldForward;      /* 0x30 */
} GemGuard_Patrol;

typedef struct Bool {
    unsigned char value; /* 0x00 */
} Bool;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void GU_AccelDescel2__FPffT0fff(float *cur, float target, float *vel, float accel, float decel, float maxSpeed);
extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC4 *pos, const Curve *curve, unsigned char *point, float speed, int loop, VEC4 *dir, float *dist, int flat);
extern void HitPoint__15GemGuard_Patrol(GemGuard_Patrol *self);

static __inline__ void Copy(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

static __inline__ void Subtract(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ float DistanceSquared(const float *a, const float *b)
{
    float x = a[0] - b[0];
    float y = a[1] - b[1];
    float z = a[2] - b[2];

    return x * x + y * y + z * z;
}

static __inline__ void Normalize(float *out, const float *v)
{
    float len2;
    float inv;

    len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len2 < 9.5367432e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    out[0] = inv * v[0];
    out[1] = inv * v[1];
    out[2] = inv * v[2];
}

static __inline__ void NormalizeOr(float *v, const float *fallback)
{
    float len2;
    float inv;

    len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len2 < 9.5367432e-07f) {
        Copy(v, fallback);
    } else {
        inv = 1.0f / sqrtf(len2);
        v[0] = inv * v[0];
        v[1] = inv * v[1];
        v[2] = inv * v[2];
    }
}

static __inline__ void Cross(float *out, const float *a, const float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ void AccelDescelVec(VEC4 *cur, const VEC4 *target, VEC4 *vel, float accel, float decel, float maxSpeed)
{
    GU_AccelDescel2__FPffT0fff(&cur->x, target->x, &vel->x, accel, decel, maxSpeed);
    GU_AccelDescel2__FPffT0fff(&cur->y, target->y, &vel->y, accel, decel, maxSpeed);
    GU_AccelDescel2__FPffT0fff(&cur->z, target->z, &vel->z, accel, decel, maxSpeed);
}

static __inline__ float DotFlat(const float *a, const float *b)
{
    return a[0] * b[0] + a[2] * b[2];
}

static __inline__ Bool IsNear(float a, float b, float epsilon)
{
    Bool result;

    result.value = fabsf(a - b) <= epsilon;
    return result;
}

void Update__15GemGuard_Patrolf(GemGuard_Patrol *self, float dt)
{
    Moby *moby = self->owner->moby;
    PathFollow *follow = self->owner->follow;
    GuardState *state = moby->state;

    switch (self->mode) {
    case 0: {
        float dist2;

        if (MOBY_GetMobyAnim__FPC4Moby(moby) != self->params->anim)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->owner->moby, self->params->anim, 0.125f, 0, 1, 0.0f);
        dist2 = DistanceSquared(&follow->pos.x, &self->owner->moby->pos.x);
        if (dist2 < 4.0f) {
            float speed;
            unsigned char point;
            unsigned char newPoint;

            if (dist2 <= self->params->catchUpDist)
                speed = self->params->speed * 2.0f;
            else
                speed = self->params->speed;
            point = follow->point;
            if (GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(&follow->pos, self->path, &follow->point, speed, 1, 0, 0, 1)) {
                self->vtable[15].fn((char *)self + self->vtable[15].delta);
            } else {
                self->vtable[16].fn((char *)self + self->vtable[16].delta);
                newPoint = follow->point;
                if (point != newPoint && self->path->points[newPoint].hit)
                    HitPoint__15GemGuard_Patrol(self);
            }
        } else {
            self->vtable[16].fn((char *)self + self->vtable[16].delta);
        }
        break;
    }
    case 1:
        break;
    case 2: {
        float time;

        Subtract(&state->turn.target.x, &self->partner->pos.x, &moby->pos.x);
        state->turn.target.y = 0.0f;
        NormalizeOr(&state->turn.target.x, &moby->forward.x);
        AccelDescelVec(&state->turn.dir, &state->turn.target, &state->turn.velocity,
                       state->turn.accel, state->turn.decel, state->turn.maxSpeed);
        Normalize(&moby->forward.x, &state->turn.dir.x);
        Cross(&moby->right.x, &moby->up.x, &moby->forward.x);
        time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
        if (time >= 11.0f * (1.0f / 25.0f) - 0.001f && time <= 11.0f * (1.0f / 25.0f) + 0.001f)
            moby->drawFlags = 2;
        if (IsNear(DotFlat(&moby->forward.x, &state->turn.target.x), 1.0f, 0.00001f).value)
            self->mode = 3;
        break;
    }
    case 3:
        break;
    case 4: {
        float time;

        Copy(&state->turn.target.x, &self->oldForward.x);
        state->turn.target.y = 0.0f;
        NormalizeOr(&state->turn.target.x, &moby->forward.x);
        AccelDescelVec(&state->turn.dir, &state->turn.target, &state->turn.velocity,
                       state->turn.accel, state->turn.decel, state->turn.maxSpeed);
        Normalize(&moby->forward.x, &state->turn.dir.x);
        Cross(&moby->right.x, &moby->up.x, &moby->forward.x);
        time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
        if (time >= 17.0f * (1.0f / 25.0f) - 0.001f && time <= 17.0f * (1.0f / 25.0f) + 0.001f)
            moby->drawFlags = 0;
        if (IsNear(DotFlat(&moby->forward.x, &state->turn.target.x), 1.0f, 0.00001f).value) {
            self->mode = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->params->anim, 0.125f, 0, 1, 0.0f);
        }
        break;
    }
    }
}
