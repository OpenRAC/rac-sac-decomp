/* KlunkGadgetbot_Position__FP4Moby -- 1672 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a gadgetbot towards its place beside the player, chosen again every 75 frames,
 * at limited speed, turns it to face the player and makes it bob up and down. The height
 * of the direction to the player is worked out and then set to 0, as in the retail code.
 * When the speed limit is passed, the retail code scales the direction to unit length a
 * second time, although it already has that length; this is kept.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 at;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float posW;
} MATRIX4;

/* A point turned round a circle by a fixed angle each frame. */
typedef struct Oscillator {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float stepCos;                  /* 0x08 */
    float stepSin;                  /* 0x0C */
} Oscillator;

typedef struct MATRIX3 {
    VEC3 left;                      /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 at;                        /* 0x18 */
} MATRIX3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct GadgetbotState {
    float health;                   /* 0x00 */
    int unk_04;
    VEC3 velocity;                  /* 0x08 */
    float startHeight;              /* 0x14 */
    VEC3 offset;                    /* 0x18 */
    VEC3 target;                    /* 0x24 */
    Oscillator bob;                 /* 0x30 */
} GadgetbotState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    GadgetbotState *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern int rand(void);
extern float sqrtf(float x);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m,
                                                           const VEC3 *v);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern void VEC_Slerp__FP4VEC3PC4VEC3T1f(VEC3 *out, const VEC3 *from, const VEC3 *to, float t);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *up, const VEC3 *at);

#define FRAME_TIME (1.0f / 50.0f)
#define ACCELERATION 12.0f
#define MAX_SPEED 6.0f

/* The first three components of a vector of four. */
static __inline__ VEC3 *Xyz(VEC4 *v)
{
    return (VEC3 *)v;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Unit vector along `in`; leaves `out` alone and returns 0 when it is too short. */
static __inline__ int Normalize(VEC3 *out, const VEC3 *in)
{
    float lengthSq = LengthSquared(in);
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return 0;
    scale = 1.0f / sqrtf(lengthSq);
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
    return 1;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void NormalizeSelf(VEC3 *v)
{
    float lengthSq = LengthSquared(v);

    if (!(lengthSq < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        Scale(v, scale);
    }
}

static __inline__ void Multiply(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(LengthSquared(v));
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ int IsEvery(float timer, int period)
{
    return (int)timer % period == 0;
}

static __inline__ void StepOscillator(Oscillator *osc)
{
    float x = osc->stepCos * osc->x - osc->stepSin * osc->y;
    float y = osc->stepCos * osc->y + osc->stepSin * osc->x;

    osc->x = x;
    osc->y = y;
}

/* Makes `dir` the new facing. */
static __inline__ void Orient(Moby *self, const VEC3 *dir)
{
    MATRIX3 basis;

    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&basis.left, &basis.up, dir);
    Copy(&basis.at, dir);
    Copy(Xyz(&self->matrix.left), &basis.left);
    Copy(Xyz(&self->matrix.up), &basis.up);
    Copy(Xyz(&self->matrix.at), &basis.at);
}

void KlunkGadgetbot_Position__FP4Moby(Moby *self)
{
    GadgetbotState *state = self->state;
    PLAYER *player = g_pActivePlayer;
    VEC3 delta;

    if (self->timer == 0.0f) {
        self->timer = (int)(Random() * 75.0f);
        Copy(&state->target, &self->matrix.pos);
    } else {
        self->matrix.pos.y -= state->bob.y * 0.5f;
    }
    if (IsEvery(self->timer, 75)) {
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(
            &delta, PLAYER_GetAimMatrix__FP6PLAYER(player), &state->offset);
        VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&delta, &delta, -1.57079637f);
        Add(&state->target, &player->pos, &delta);
    }
    Subtract(&delta, &state->target, &self->matrix.pos);
    if (Length(&state->velocity) > 1.5f * FRAME_TIME && Dot(&delta, &state->velocity) < 0.0f) {
        Scale(&state->velocity, 0.8f);
    } else {
        unsigned char moving = Normalize(&delta, &delta);

        if (moving) {
            VEC3 before;
            VEC3 step;

            Copy(&before, &state->velocity);
            Multiply(&step, &delta, ACCELERATION * FRAME_TIME * FRAME_TIME);
            AddTo(&state->velocity, &step);
            if (LengthSquared(&state->velocity) > MAX_SPEED * FRAME_TIME * (MAX_SPEED * FRAME_TIME)) {
                Copy(&state->velocity, &before);
                NormalizeSelf(&delta);
                Scale(&delta, MAX_SPEED * FRAME_TIME);
                VEC_Slerp__FP4VEC3PC4VEC3T1f(&state->velocity, &state->velocity, &delta,
                                             4.0f * FRAME_TIME);
            }
        }
    }
    {
        VEC3 facing;

        Subtract(&facing, &g_pActivePlayer->pos, &self->matrix.pos);
        facing.y = 0.0f;
        Normalize(&facing, &facing);
        VEC_Slerp__FP4VEC3PC4VEC3T1f(&facing, Xyz(&self->matrix.at), &facing, 4.0f * FRAME_TIME);
        Orient(self, &facing);
    }
    StepOscillator(&state->bob);
    self->matrix.pos.y += state->bob.y * 0.5f;
    self->timer += 1.0f;
}
