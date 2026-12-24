/* SentryTurret02_AnimCallback__FP4Moby -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a shot from each barrel of the turret when one is due, then updates the
 * effects attached to it. The copied height of the aim is overwritten at once by
 * the turret's own pitch. The w of the right and up axes is cleared twice, as in
 * the retail code.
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

typedef struct EffectCallbackManager {
    char pad_00[0x4];
} EffectCallbackManager;

typedef struct TurretState {
    char pad_00[0xEC];
    float pitch; /* 0xEC */
    char pad_F0[0x4];
    unsigned char shouldFire; /* 0xF4 */
    char pad_F5[0x3];
    EffectCallbackManager effects; /* 0xF8 */
} TurretState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    TurretState *state; /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern const VEC3 D_L04_002CE650;
extern const VEC3 D_L04_002CE660;

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *mtx, const VEC3 *v);
extern Moby *SentryTurret02Shot_Spawn__FP7MATRIX4P4Mobyb(MATRIX4 *mtx, Moby *owner, int flag);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *object);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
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
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

/* Fills the other two axes of a matrix whose forward axis is set. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, (const VEC4 *)up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

void SentryTurret02_AnimCallback__FP4Moby(Moby *self)
{
    TurretState *state = self->state;

    if (state->shouldFire) {
        MATRIX4 mtx;

        Copy((VEC3 *)&mtx.forward, (const VEC3 *)&self->matrix.forward);
        mtx.forward.y = -state->pitch;
        Normalize(&mtx.forward);
        BuildBasis(&mtx, &G_UpVector);
        SetAffine(&mtx);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&mtx.pos, &self->matrix, &D_L04_002CE650);
        SentryTurret02Shot_Spawn__FP7MATRIX4P4Mobyb(&mtx, self, 1);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&mtx.pos, &self->matrix, &D_L04_002CE660);
        SentryTurret02Shot_Spawn__FP7MATRIX4P4Mobyb(&mtx, self, 0);
        state->shouldFire = 0;
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
