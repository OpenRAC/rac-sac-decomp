/* Lvl02Car_UpdateSecret__FP4Moby -- 1228 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the secret car: it sinks, waits below for a while and rises again once the
 * player stands on it, carrying the player along.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct CarState {
    char pad_00[0x68];
    VEC3 home;                      /* 0x68 */
    int field_74;                   /* 0x74 */
    unsigned char field_78;         /* 0x78 */
} CarState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    CarState *state;                /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x22C];
    Moby *ground;                   /* 0x22C */
    char pad_230[0x34];
    unsigned int abilities;         /* 0x264 */
    char pad_268[0x64];
    float groundHeight;             /* 0x2CC */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Makes the axes of a matrix perpendicular again, keeping its forward axis. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Eases from one value to another, slow at both ends. */
static __inline__ float SmoothStep(float from, float to, float t)
{
    float value;

    if (t <= 0.0001f) {
        value = from;
    } else if (t >= 0.999f) {
        value = to;
    } else {
        float t2 = t * t;

        value = (to - from) * (t2 * -2.0f * t + t2 * 3.0f) + from;
    }
    return value;
}

typedef struct Bool {
    unsigned char value;            /* 0x00 */
} Bool;

static __inline__ Bool IsNearlyEqual(float a, float b)
{
    Bool result;

    result.value = fabsf(a - b) <= 0.00001f;
    return result;
}

/* Advances the timer of a move and stops it at its end. */
static __inline__ void AdvanceTimer(Moby *self)
{
    self->timer += 1.0f / (2.5f * 25.0f);
    if (self->timer > 1.0f) {
        self->timer = 1.0f;
    }
}

void Lvl02Car_UpdateSecret__FP4Moby(Moby *self)
{
    CarState *state = self->state;
    PLAYER *player = g_pActivePlayer;
    float oldHeight = self->matrix.pos.y;

    if (self->phase == 2) {
        float top = state->home.y;
        float bottom = top - 5.0f;

        AdvanceTimer(self);
        self->matrix.pos.y = SmoothStep(top, bottom, self->timer);
        if (IsNearlyEqual(self->timer, 1.0f).value) {
            self->timer = 0.0f;
            self->phase = 1;
        }
    } else if (self->phase == 1) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 6.0f && player->ground == self) {
            self->phase = 0;
            self->timer = 0.0f;
        }
    } else if (self->phase == 0) {
        float top = state->home.y;
        float bottom = top - 5.0f;

        AdvanceTimer(self);
        self->matrix.pos.y = SmoothStep(bottom, top, self->timer);
        if (IsNearlyEqual(self->timer, 1.0f).value) {
            self->mode = 0;
            state->field_78 = 0;
        }
    }
    Orthonormalize(&self->matrix);
    MOBY_Moved__FP4Moby(self);
    if (player->ground == self && (player->abilities & 2)) {
        player->groundHeight += self->matrix.pos.y - oldHeight;
    }
}
