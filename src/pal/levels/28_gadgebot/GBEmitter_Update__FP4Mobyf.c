/* GBEmitter_Update__FP4Mobyf -- 1008 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the targets of the emitter. While it has one, its sound plays and it
 * charges; otherwise the sound stops and it loses its charge. The more it is
 * charged, the faster it turns around its vertical axis.
 *
 * The retail code also counts to three in a loop with an empty body.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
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

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank, id;
} SOUND_ASSET_HANDLE;

typedef struct SoundHandle {
    int id;
} SoundHandle;

typedef struct EmitterState {
    char pad_00[0x44];
    int targetCount;                /* 0x44 */
    void *energyTarget;             /* 0x48 */
    SoundHandle sound;              /* 0x4C */
} EmitterState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    EmitterState *state;            /* 0x58 */
    char pad_5C[0x14];
    float charge;                   /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
} Moby;

extern SoundHandle G_invalidSoundHandle;
extern const SOUND_ASSET_HANDLE D_L28_00338DA0;
extern float sqrtf(float x);
extern void GBEmitter_UpdateTargets__FP4Moby(Moby *self);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *asset);

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *asset, const VEC3 *pos,
    float volume, float pitch, int a, float b, float c, float d);

extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stopFlag);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *matrix, float angle);

extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in,
    const MATRIX3 *rotation);

/* The asset is passed by value, which hands the callee a copy. */
static __inline__ int IsAssetValid(const SOUND_ASSET_HANDLE *asset)
{
    SOUND_ASSET_HANDLE copy = *asset;

    return SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&copy);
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
    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Makes the axes of a matrix square again around its forward axis. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ float SmoothStep(const float *from, const float *to, float t)
{
    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    return (*to - *from) * (t * t * -2.0f * t + t * t * 3.0f) + *from;
}

void GBEmitter_Update__FP4Mobyf(Moby *self, float dt)
{
    EmitterState *state = self->state;
    unsigned int i;

    GBEmitter_UpdateTargets__FP4Moby(self);
    for (i = 0; i < 3; i++)
        ;
    if (state->targetCount > 0) {
        if (!SOUND_IsHandleValid__FUi(state->sound.id)) {
            if (IsAssetValid(&D_L28_00338DA0))
                state->sound.id = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                    &D_L28_00338DA0, (const VEC3 *)&self->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        self->drawDistance = 0;
        self->charge += 1.0f / 25.0f;
        if (self->charge > 1.0f)
            self->charge = 1.0f;
    } else {
        if (SOUND_IsHandleValid__FUi(state->sound.id)) {
            SOUND_StopPositionalSound__FUib(state->sound.id, 0);
            state->sound = G_invalidSoundHandle;
        }
        self->drawDistance = 30;
        self->charge -= 1.0f / 25.0f;
        if (self->charge < 0.0f)
            self->charge = 0.0f;
    }
    if (self->charge > 0.0f) {
        float from = 0.0f;
        float to = 0.4f;
        float angle = SmoothStep(&from, &to, self->charge);
        MATRIX3 rotation;

        VEC_ConstructRotYMat3__FP7MATRIX3f(&rotation, angle);
        VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
        Orthonormalize(&self->matrix);
    }
}
