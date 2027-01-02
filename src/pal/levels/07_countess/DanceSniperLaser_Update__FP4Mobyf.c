/* DanceSniperLaser_Update__FP4Mobyf -- 1040 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the laser bolt of a sniper. At the end of its flight it leaves a spark and
 * either ricochets in a random upward direction or kills the sniper it was aimed
 * at and disappears.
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

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct DanceSniperLaserState {
    char pad_00[0x8];
    float distance;      /* 0x08 */
    struct Moby *sniper; /* 0x0C */
} DanceSniperLaserState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x6];
    unsigned char phase; /* 0x46 */
    char pad_47[0x11];
    DanceSniperLaserState *state; /* 0x58 */
    char pad_5C[0x14];
    float travelled; /* 0x70 */
} Moby;

typedef struct SparkParticle {
    float life;         /* 0x00 */
    VEC3 pos;           /* 0x04 */
    const void *config; /* 0x10 */
} SparkParticle;

struct DRAW_RenderContext;

extern const VEC3 G_UpVector;
extern int D_L07_0025B160;
extern const char D_L07_0025B168[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern void DanceSniper_Kill__FP4Moby(Moby *sniper);
extern void DanceSniperLaser_Draw__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *render, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const struct DRAW_RenderContext *render, void *data), void *data, unsigned int flags);

static __inline__ void AddScaled(VEC4 *v, const VEC4 *dir, float scale)
{
    v->x += dir->x * scale;
    v->y += dir->y * scale;
    v->z += dir->z * scale;
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

static __inline__ void RandomDirection(VEC4 *out)
{
    float angle, c, s, r;

    out->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    c = cosf(angle);
    s = SinFromCos(angle, c);
    r = sqrtf(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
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

/* Completes an upright matrix whose forward axis is set. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void EmitSpark(const VEC4 *pos, const void *config)
{
    int count;
    SparkParticle *particle = PAR_Emit__FPiii(&count, D_L07_0025B160, 1);

    if (count != 0) {
        particle->life = 1.0f;
        particle->pos = *(const VEC3 *)pos;
        particle->config = config;
    }
}

void DanceSniperLaser_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    DanceSniperLaserState *state = self->state;

    AddScaled(&self->matrix.pos, &self->matrix.forward, 10.0f * (1.0f / 25.0f));
    self->travelled += 10.0f * (1.0f / 25.0f);
    if (self->travelled >= state->distance) {
        EmitSpark(&self->matrix.pos, D_L07_0025B168);
        if (self->phase != 0) {
            RandomDirection(&self->matrix.forward);
            self->matrix.forward.y = fabsf(self->matrix.forward.y);
            BuildBasis(&self->matrix, &G_UpVector);
            self->phase = 0;
            state->distance = 20.0f;
            self->travelled = 0.0f;
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x290E6083, &self->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        } else {
            if (state->sniper != 0) {
                DanceSniper_Kill__FP4Moby(state->sniper);
            }
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(DanceSniperLaser_Draw__FPC18DRAW_RenderContextPv, self, 0);
}
