/* PorkBomb_Update__FP4Mobyf -- 1396 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Grows a thrown pork bomb, moves and rolls it as a ball, and sets it off when it
 * runs out of time, comes to rest or gets near a target. An exploded bomb is
 * destroyed after a short delay.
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
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct CollSurfaceInfo {
    int unk_00[8];
} CollSurfaceInfo;

typedef struct BALLPHYSICS_Config {
    float gravity;              /* 0x00 */
    float spinDamping;          /* 0x04 */
} BALLPHYSICS_Config;

typedef struct BALLPHYSICS_Body {
    unsigned char flags;        /* 0x00 */
    unsigned char unk_01;       /* 0x01 */
    unsigned short id;          /* 0x02 */
    VEC3 velocity;              /* 0x04 */
    VEC3 spinAxis;              /* 0x10 */
    float spinSin;              /* 0x1C */
    float spinCos;              /* 0x20 */
    float timer;                /* 0x24 */
    char pad_28[0xC];
    float groundTimer;          /* 0x34 */
} BALLPHYSICS_Body;

typedef struct PorkBombState {
    char pad_00[0x8];
    BALLPHYSICS_Body body;      /* 0x08 */
    float scale;                /* 0x40 */
    float unk_44;               /* 0x44 */
    float unk_48;               /* 0x48 */
    float unk_4C;               /* 0x4C */
} PorkBombState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    PorkBombState *state;       /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                /* 0x70 */
} Moby;

struct BALLPHYSICS_Dispatcher;

extern char g_porkBomb_physics[];
extern const BALLPHYSICS_Config D_L03_003DA788;
extern SOUND_ASSET_HANDLE D_L03_003DA780;

extern float sqrtf(float x);
extern void BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
    BALLPHYSICS_Body *body, struct BALLPHYSICS_Dispatcher *dispatcher, VEC3 *position, CollSurfaceInfo *surface,
    const BALLPHYSICS_Config *config, float radius, float range);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int flag, float distance, unsigned char channel, int extra);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *in);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX3 *in);
extern void MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(MATRIX3 *out, const MATRIX3 *m, int op, float x, float y, float z, float s, float c);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int PorkBomb_ProxDetect__FPC4VEC3f(const VEC3 *center, float radius);
extern void PorkBomb_Explode__FP4Moby(Moby *self);
extern void PorkBomb_Transform__FP4MobyPC4VEC4f(Moby *self, const VEC4 *pos, float scale);

/* Slows down the roll of a bomb that has come to rest. */
static __inline__ void DampSpin(PorkBombState *state, const BALLPHYSICS_Config *config)
{
    float damping = config->spinDamping;
    float c = state->body.spinCos * damping + (1.0f - damping);
    float s = state->body.spinSin * damping;
    float inverse = 1.0f / sqrtf(c * c + s * s);

    state->body.spinCos = c * inverse;
    state->body.spinSin = s * inverse;
}

/* Moves the bomb, or only slows its roll once it has come to rest. */
static __inline__ void Simulate(PorkBombState *state, struct BALLPHYSICS_Dispatcher *dispatcher,
    VEC3 *position, CollSurfaceInfo *surface, const BALLPHYSICS_Config *config, float radius, float range)
{
    BALLPHYSICS_Body *body = &state->body;

    if (body->flags & 4) {
        DampSpin(state, config);
    } else {
        BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
            body, dispatcher, position, surface, config, radius, range);
    }
}

static __inline__ int HasJustBounced(const BALLPHYSICS_Body *body)
{
    return (body->flags & 0x15) == 0x10 && body->groundTimer <= 1.0f;
}

static __inline__ void Normalize(VEC4 *out, const VEC4 *in)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;

    if (lengthSq < 9.53674316e-07f) {
        *out = *in;
    } else {
        float length = sqrtf(lengthSq);
        float inverse = 1.0f / length;

        out->x = in->x * inverse;
        out->y = in->y * inverse;
        out->z = in->z * inverse;
    }
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Makes the three axes perpendicular again, keeping the forward one. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward, &m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right, &m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void RotateAxis(MATRIX3 *out, const MATRIX3 *m, const VEC3 *axis, float s, float c)
{
    MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(out, m, 0, axis->x, axis->y, axis->z, s, c);
}

/* Turns a matrix by the roll of the ball in one frame. */
static __inline__ void Roll(MATRIX3 *m, const BALLPHYSICS_Body *body)
{
    RotateAxis(m, m, &body->spinAxis, body->spinSin, body->spinCos);
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleAxes(MATRIX4 *m, float scale)
{
    Scale(&m->right, scale);
    Scale(&m->up, scale);
    Scale(&m->forward, scale);
}

void PorkBomb_Update__FP4Mobyf(Moby *self, float dt)
{
    PorkBombState *state = self->state;

    switch ((int)self->mode) {
    case 0:
        break;
    case 1: {
        CollSurfaceInfo surface;
        MATRIX3 rotation;
        unsigned char bounced;

        self->timer += 1.0f / 25.0f;
        state->unk_48 += state->unk_4C;
        if (self->timer >= 3.0f || state->unk_48 >= state->unk_44) {
            PorkBomb_Explode__FP4Moby(self);
            return;
        }
        state->scale += 0.08f;
        if (state->scale > 2.5f)
            state->scale = 2.5f;
        Simulate(state, (struct BALLPHYSICS_Dispatcher *)g_porkBomb_physics, (VEC3 *)&self->matrix.pos,
            &surface, &D_L03_003DA788, state->scale * 0.135f, 250.0f);
        bounced = HasJustBounced(&state->body);
        if (bounced)
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA780, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        if ((state->body.flags & 4) || PorkBomb_ProxDetect__FPC4VEC3f((VEC3 *)&self->matrix.pos, 1.2f)) {
            PorkBomb_Explode__FP4Moby(self);
            return;
        }
        Orthonormalize(&self->matrix);
        VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&rotation, &self->matrix);
        Roll(&rotation, &state->body);
        VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &rotation);
        ScaleAxes(&self->matrix, state->scale);
        break;
    }
    case 2:
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 0.35f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        PorkBomb_Transform__FP4MobyPC4VEC4f(self, &self->matrix.pos, 4.0f);
        break;
    }
}
