/* ThrowTie_UpdateMotion__FP4MobyP15ThrowTieContentP6PLAYER -- 2036 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flies the thrown tie: speeds it up, steers it smoothly towards its target,
 * spins it around its up axis and drags the ribbons behind its edge.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC4 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC3 right;   /* 0x00 */
    float rightW;
    VEC3 forward; /* 0x10 */
    float forwardW;
    VEC3 up;      /* 0x20 */
    float upW;
    VEC3 pos;     /* 0x30 */
    float posW;
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby; /* 0x260 */
} PLAYER;

typedef struct RIBBON_LinearPoint {
    VEC3 pos;     /* 0x00 */
    VEC3 side;    /* 0x0C */
    float scale;  /* 0x18 */
    float unk_1C; /* 0x1C */
} RIBBON_LinearPoint;

typedef struct RIBBON_LinearGroup {
    char pad_00[0x1C];
} RIBBON_LinearGroup;

typedef struct SpringParams {
    float accel, decel, maxSpeed;
} SpringParams;

typedef struct ThrowTieContent {
    PLAYER *player;            /* 0x000 */
    RIBBON_LinearGroup ribbon; /* 0x004 */
    RIBBON_LinearGroup trail;  /* 0x020 */
    char pad_03C[0xD0];
    float speed;               /* 0x10C */
    VEC3 dir;                  /* 0x110 */
    VEC3 idealDir;             /* 0x11C */
    VEC3 dirVelocity;          /* 0x128 */
    VEC3 idealUp;              /* 0x134 */
    VEC3 upVelocity;           /* 0x140 */
    char pad_14C[0xC];
    Moby *target;              /* 0x158 */
    char pad_15C[0x7C];
    unsigned char homing;      /* 0x1D8 */
    char pad_1D9[7];
    unsigned char level;       /* 0x1E0 */
} ThrowTieContent;

extern const SpringParams D_L01_0026CB10;
extern const SpringParams D_L01_002AE378;
extern const SpringParams D_L01_002AE388;
extern float D_L01_0026CB30;

extern float sqrtf(float x);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void ThrowTie_UpdateIdealDir__FP4Moby(Moby *self);
extern void GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams(VEC3 *value, VEC3 *velocity, const VEC3 *target, const SpringParams *params);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *output, const MATRIX4 *input, const MATRIX3 *rotation);
extern void RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(RIBBON_LinearGroup *group, const RIBBON_LinearPoint *point, float width, int b);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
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

void ThrowTie_UpdateMotion__FP4MobyP15ThrowTieContentP6PLAYER(Moby *self, ThrowTieContent *state, PLAYER *player)
{
    VEC3 vec;
    VEC3 toTarget;
    MATRIX3 rotation;
    RIBBON_LinearPoint point;
    const SpringParams *params;

    state->speed += 0.06f;
    if (state->speed > 0.5f) {
        state->speed = 0.5f;
    }

    if (state->target != 0 && (state->homing || state->target == player->moby)) {
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->target, &vec, 0, 1);
        if (DistanceSquared(&vec, &self->matrix.pos) > 0.0f || state->target == player->moby) {
            ThrowTie_UpdateIdealDir__FP4Moby(self);
            params = &D_L01_0026CB10;
            if (DistanceSquared(&self->matrix.pos, &vec) < 2.0f) {
                params = &D_L01_002AE378;
            }
            GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams(&state->dir, &state->dirVelocity, &state->idealDir, params);
            Normalize(&state->dir);
        } else {
            Subtract(&toTarget, &vec, &self->matrix.pos);
            Normalize(&toTarget);
            if (Dot(&state->dir, &toTarget) >= 0.9f) {
                state->homing = 0;
            }
        }
    } else {
        GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams(&state->dir, &state->dirVelocity, &state->idealDir, &D_L01_0026CB10);
        Normalize(&state->dir);
    }

    AddScaled(&self->matrix.pos, &state->dir, state->speed);

    GU_AccelDescelFrameCorrect__FP4VEC3T0RC4VEC3RC12SpringParams(&self->matrix.up, &state->upVelocity, &state->idealUp, &D_L01_002AE388);
    Normalize(&self->matrix.up);
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &self->matrix.up, 0.75f);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);

    Normalize(&self->matrix.up);
    Cross(&self->matrix.right, &self->matrix.forward, &self->matrix.up);
    self->matrix.rightW = 0.0f;
    Normalize(&self->matrix.right);
    Cross(&self->matrix.forward, &self->matrix.up, &self->matrix.right);
    self->matrix.forwardW = 0.0f;

    point.scale = 1.0f;
    point.unk_1C = 0.0f;
    Cross(&vec, &state->dir, &self->matrix.up);
    Normalize(&vec);
    Copy(&point.side, &vec);
    Copy(&point.pos, &self->matrix.pos);
    RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(&state->ribbon, &point, D_L01_0026CB30, 0);
    if (state->level) {
        RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(&state->trail, &point, D_L01_0026CB30, 0);
    }
}
