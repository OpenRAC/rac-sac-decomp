/* ShardGunShell_Update__FP4Mobyf -- 1304 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves an ejected shard gun shell: simulates it until it comes to rest, spins it and
 * leaves a dust trail, then fades it out and destroys it.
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
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC4 row[3];
} MATRIX3;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct BallConfig {
    float unk_00; /* 0x00 */
    float spinDamping; /* 0x04 */
} BallConfig;

typedef struct ShellState {
    unsigned char flags; /* 0x00 */
    char pad_01[0xF];
    VEC3 axis; /* 0x10 */
    float spinSin; /* 0x1C */
    float spinCos; /* 0x20 */
    char pad_24[0x14];
    float alpha; /* 0x38 */
    float dustCount; /* 0x3C */
} ShellState;

typedef struct DustEmitter {
    VEC4 pos; /* 0x00 */
} DustEmitter;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    ShellState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    unsigned int color; /* 0x68 */
} Moby;

extern char g_shardgunShell_physics[];
extern const BallConfig D_L03_002963A0;
extern struct {
    int effect;
} D_L03_002963F4;
extern DustEmitter D_L03_002963F8;

extern float sqrtf(float x);
extern float floorf(float x);
extern void BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(ShellState *body, void *dispatcher, VEC4 *pos, CollSurfaceInfo *surface, const BallConfig *config, float radius, float speed);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *in);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX3 *in);
extern void MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(MATRIX3 *out, const MATRIX3 *m, int op, float x, float y, float z, float s, float c);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int effect, const DustEmitter *emitter, int count, float start, float step);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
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

static __inline__ void Scale(VEC4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* Damps the spin of a resting body, or simulates a moving one. */
static __inline__ void UpdateBody(ShellState *body, void *dispatcher, VEC4 *pos, CollSurfaceInfo *surface, const BallConfig *config)
{
    if (body->flags & 4) {
        float damping = config->spinDamping;
        float c = body->spinCos * damping + (1.0f - damping);
        float s = body->spinSin * damping;
        float inv;

        inv = 1.0f / sqrtf(c * c + s * s);
        body->spinCos = c * inv;
        body->spinSin = s * inv;
    } else {
        BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(body, dispatcher, pos, surface, config, 0.238000005f, 70.0f);
    }
}

/* Makes the axes of a matrix perpendicular and of unit length again. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void Rotate(MATRIX3 *m, const VEC3 *axis, float s, float c)
{
    MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(m, m, 0, axis->x, axis->y, axis->z, s, c);
}

/* Adds a frame's particles to the pending count and emits its whole part. */
static __inline__ void EmitDust(int effect, const DustEmitter *emitter, float *pending, float rate)
{
    float step;
    float before;
    float total;
    float count;

    if (rate != 0.0f)
        step = 1.0f / rate;
    else
        step = 0.0f;
    before = *pending;
    total = before + rate;
    count = floorf(total);
    if (count > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(effect, emitter, (int)count, (1.0f - before) * step, step);
        *pending = total - count;
    } else {
        *pending = total;
    }
}

void ShardGunShell_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    ShellState *state = self->state;

    if (self->mode == 0) {
        CollSurfaceInfo surface;
        MATRIX3 rotation;

        UpdateBody(state, g_shardgunShell_physics, &self->matrix.pos, &surface, &D_L03_002963A0);
        if (state->flags & 4) {
            self->mode = 1;
            self->flags |= 0x40;
            self->color = 0xFFFFFFFF;
            state->alpha = 255.0f;
        }
        Orthonormalize(&self->matrix);
        VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&rotation, &self->matrix);
        Rotate(&rotation, &state->axis, state->spinSin, state->spinCos);
        VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &rotation);
        Scale(&self->matrix.right, 1.39999998f);
        Scale(&self->matrix.up, 1.39999998f);
        Scale(&self->matrix.forward, 1.39999998f);
        Copy3(&D_L03_002963F8.pos, &self->matrix.pos);
        EmitDust(D_L03_002963F4.effect, &D_L03_002963F8, &state->dustCount, 1.0f);
    } else if (state->alpha != 0.0f) {
        state->alpha -= 510.0f * (1.0f / 25.0f);
        if (state->alpha < 0.0f) {
            state->alpha = 0.0f;
        }
        self->color = ((unsigned int)state->alpha << 24) | (self->color & 0xFFFFFF);
    } else {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
