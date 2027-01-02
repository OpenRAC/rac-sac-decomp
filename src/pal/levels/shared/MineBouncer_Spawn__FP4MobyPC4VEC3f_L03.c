/* MineBouncer_Spawn__FP4MobyPC4VEC3f -- 1212 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a bouncing mine at the owner's place, upright on the owner's axes, and
 * throws it with the given velocity and a slow spin around a random axis.
 */

typedef struct VEC3 {
    float x;                /* 0x00 */
    float y;                /* 0x04 */
    float z;                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                /* 0x00 */
    float y;                /* 0x04 */
    float z;                /* 0x08 */
    float w;                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
} MATRIX4;

typedef struct BALLPHYSICS_Body {
    char pad_00[0x4C];
} BALLPHYSICS_Body;

typedef struct MineBouncerState {
    BALLPHYSICS_Body body;  /* 0x00 */
    unsigned int lifeFrames; /* 0x4C */
    unsigned int spawnFrame; /* 0x50 */
} MineBouncerState;

typedef struct Moby {
    MATRIX4 matrix;         /* 0x00 */
    char pad_40[0x18];
    MineBouncerState *state; /* 0x58 */
    char pad_5C[0x14];
    float timer;            /* 0x70 */
} Moby;

typedef struct FrameCounter {
    unsigned int frames;
} FrameCounter;

extern FrameCounter g_frameCount;
extern char g_mBouncer_physics[];
extern const char D_L03_00295E50[];

extern float sqrtf(float x);
extern float cosf(float x);
extern int rand(void);
extern unsigned int fptoui(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char flag);
extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
    BALLPHYSICS_Body *body, void *dispatcher, const void *config, const VEC3 *velocity, const VEC3 *axis,
    float spinSin, float spinCos);

static __inline__ void CopyMatrix(MATRIX4 *d, const MATRIX4 *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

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

/* Normalizes the forward axis and squares the other two up with it. */
static __inline__ void Orthogonalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

/* A direction spread evenly over the unit sphere. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float c;
    float s;
    float r;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }
    r = sqrtf(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

/* The sine and cosine of an angle; the sine takes the angle's sign. */
static __inline__ void SinCos(float angle, float *s, float *c)
{
    *s = angle < 0.0f ? -1.0f : 1.0f;
    *c = cosf(angle);
    *s *= sqrtf(1.0f - *c * *c);
}

Moby *MineBouncer_Spawn__FP4MobyPC4VEC3f(Moby *self, const VEC3 *velocity, float lifeFrames)
{
    MATRIX4 matrix;
    Moby *mine;

    CopyMatrix(&matrix, &self->matrix);
    Orthogonalize(&matrix);
    mine = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xBFCCD62F, 0xBFCCD62F, &matrix, 0);
    if (mine != 0) {
        MineBouncerState *state = mine->state;
        VEC3 axis;
        VEC3 start;
        float spinCos;
        float spinSin;

        state->lifeFrames = fptoui(lifeFrames);
        state->spawnFrame = g_frameCount.frames;
        mine->timer = 5.0f;
        RandomDirection(&axis);
        SinCos(0.1f, &spinSin, &spinCos);
        start.x = velocity->x * (12.0f * (1.0f / 50.0f));
        start.y = velocity->y * (12.0f * (1.0f / 50.0f)) + (9.0f * (1.0f / 50.0f));
        start.z = velocity->z * (12.0f * (1.0f / 50.0f));
        BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(
            &state->body, g_mBouncer_physics, D_L03_00295E50, &start, &axis, spinSin, spinCos);
    }
    return mine;
}
