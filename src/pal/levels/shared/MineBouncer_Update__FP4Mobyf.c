/* MineBouncer_Update__FP4Mobyf -- 936 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a bouncer mine: simulates it as a ball or slows its spin once it
 * rests, detonates it when its time is up, when it rests or when a target is
 * near, and otherwise turns its matrix by the spin of the body.
 * The surface that the simulation reports is not read.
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

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct BALLPHYSICS_Config {
    float unk_00;                   /* 0x00 */
    float spinKept;                 /* 0x04 */
} BALLPHYSICS_Config;

typedef struct BALLPHYSICS_Body {
    unsigned char flags;            /* 0x00 */
    char pad_01[0xF];
    VEC3 spinAxis;                  /* 0x10 */
    float spinSin;                  /* 0x1C */
    float spinCos;                  /* 0x20 */
    char pad_24[0x24];
} BALLPHYSICS_Body;

typedef struct BouncerState {
    BALLPHYSICS_Body body;          /* 0x00 */
    int unk_48;                     /* 0x48 */
    int level;                      /* 0x4C */
} BouncerState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    BouncerState *state;            /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    unsigned int unk_00[8];
} CollSurfaceInfo;

struct BALLPHYSICS_Dispatcher;

extern struct BALLPHYSICS_Dispatcher g_mBouncer_physics;
extern BALLPHYSICS_Config D_L03_00295E50;
extern const float D_L03_002D7728[];

extern float sqrtf(float x);
extern void MineBouncer_Detonate__FP4Moby(Moby *moby);
extern int MineBouncer_ProxDetect__FPC4VEC3f(const VEC3 *pos, float radius);
extern void BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
    BALLPHYSICS_Body *body, struct BALLPHYSICS_Dispatcher *dispatcher, VEC3 *pos,
    CollSurfaceInfo *surface, const BALLPHYSICS_Config *config, float radius, float maxSpeed);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *in);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX3 *in);
extern void MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(MATRIX3 *out,
    const MATRIX3 *m, int op, float x, float y, float z, float s, float c);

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

static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Moves the spin a step towards the identity rotation. */
static __inline__ void DampSpin(BALLPHYSICS_Body *body, float kept)
{
    float c = body->spinCos * kept + (1.0f - kept);
    float s = body->spinSin * kept;
    float inv;

    inv = 1.0f / sqrtf(c * c + s * s);
    body->spinCos = c * inv;
    body->spinSin = s * inv;
}

static __inline__ void Simulate(BALLPHYSICS_Body *body, struct BALLPHYSICS_Dispatcher *dispatcher,
    VEC3 *pos, CollSurfaceInfo *surface, const BALLPHYSICS_Config *config)
{
    if (body->flags & 4) {
        DampSpin(body, config->spinKept);
    } else {
        BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
            body, dispatcher, pos, surface, config, 0.15f, 250.0f);
    }
}

static __inline__ void RotateAxis(MATRIX3 *m, const VEC3 *axis, float s, float c)
{
    MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(m, m, 0, axis->x, axis->y,
        axis->z, s, c);
}

void MineBouncer_Update__FP4Mobyf(Moby *moby, float dt)
{
    BouncerState *state = moby->state;
    CollSurfaceInfo surface;
    MATRIX3 rotation;
    VEC3 *pos;

    moby->timer -= dt;
    if (moby->timer <= 0.0f) {
        MineBouncer_Detonate__FP4Moby(moby);
        return;
    }
    pos = (VEC3 *)&moby->matrix.pos;
    Simulate(&state->body, &g_mBouncer_physics, pos, &surface, &D_L03_00295E50);
    if ((state->body.flags & 4)
        || MineBouncer_ProxDetect__FPC4VEC3f(pos, D_L03_002D7728[state->level])) {
        MineBouncer_Detonate__FP4Moby(moby);
        return;
    }
    Orthonormalize(&moby->matrix);
    VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&rotation, &moby->matrix);
    RotateAxis(&rotation, &state->body.spinAxis, state->body.spinSin, state->body.spinCos);
    VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&moby->matrix, &rotation);
}
