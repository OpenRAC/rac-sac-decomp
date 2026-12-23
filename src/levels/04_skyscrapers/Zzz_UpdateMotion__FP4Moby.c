/* Zzz_UpdateMotion__FP4Moby -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a sleep letter sideways and upward, the rise swaying with an angle whose
 * sine and cosine are advanced by a fixed step every frame.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct ZzzConfig {
    char pad_00[4];
    float riseSpeed;                /* 0x04 */
    float sideSpeed;                /* 0x08 */
} ZzzConfig;

typedef struct ZzzState {
    const ZzzConfig *config;        /* 0x00 */
    float stepSin;                  /* 0x04 */
    float stepCos;                  /* 0x08 */
    float sine;                     /* 0x0C */
    float cosine;                   /* 0x10 */
} ZzzState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    ZzzState *state;                /* 0x58 */
} Moby;

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

void Zzz_UpdateMotion__FP4Moby(Moby *self)
{
    ZzzState *state = self->state;
    const ZzzConfig *config = state->config;
    VEC3 velocity;
    float cosine;
    float sine;

    Scale(&velocity, (const VEC3 *)&self->right, config->sideSpeed);
    AddScaled(&velocity, (const VEC3 *)&self->up, config->riseSpeed + config->riseSpeed * state->cosine);
    Add((VEC3 *)&self->pos, &velocity);

    cosine = state->cosine * state->stepCos - state->sine * state->stepSin;
    sine = state->sine * state->stepCos + state->cosine * state->stepSin;
    state->sine = sine;
    state->cosine = cosine;
}
