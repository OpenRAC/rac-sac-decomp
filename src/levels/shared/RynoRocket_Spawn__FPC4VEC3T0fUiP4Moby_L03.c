/* RynoRocket_Spawn__FPC4VEC3T0fUiP4Moby -- 736 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a rocket at a position, turned along its direction, and starts its launch
 * sound and random spin side. The w column is
 * zeroed by the basis and once more when the matrix is made affine, as in the retail.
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

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00; /* 0x00 */
    unsigned int word_04; /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct RynoRocketState {
    char pad_00[0x4];
    struct Moby *target; /* 0x04 */
    unsigned int field_08; /* 0x08 */
    VEC3 direction; /* 0x0C */
    float speed; /* 0x18 */
    signed char spinSide; /* 0x1C */
    char pad_1D[0x3];
    int sound; /* 0x20 */
    float pitch; /* 0x24 */
    float yaw; /* 0x28 */
    void *trail; /* 0x2C */
} RynoRocketState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    RynoRocketState *state; /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern const SOUND_ASSET_HANDLE D_L03_003DAA78;

extern float sqrtf(float x);
extern float floorf(float x);
extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char arg);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int flag, float distance, unsigned char arg, int last);
extern void VEC_DirToYawPitch__FPfT0PC4VEC3(float *yaw, float *pitch, const VEC3 *direction);
extern void RynoRocket_Scale__FP4Moby(Moby *self);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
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

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ float RandomSign(void)
{
    return floorf(rand() * (1.0f / 2147483648.0f) + 0.5f) * 2.0f - 1.0f;
}

Moby *RynoRocket_Spawn__FPC4VEC3T0fUiP4Moby(const VEC3 *pos, const VEC3 *direction, float speed, unsigned int arg, Moby *target)
{
    MATRIX4 matrix;
    Moby *moby;

    Copy((VEC3 *)&matrix.forward, direction);
    matrix.forward.w = 0.0f;
    BuildBasis(&matrix, &G_UpVector);
    Copy((VEC3 *)&matrix.pos, pos);
    SetAffine(&matrix);

    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x814DC15A, 0x814DC15A, &matrix, 0);
    if (moby != 0) {
        RynoRocketState *state = moby->state;

        state->target = target;
        state->field_08 = arg;
        state->speed = speed;
        state->spinSide = RandomSign();
        Copy(&state->direction, direction);
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L03_003DAA78, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        VEC_DirToYawPitch__FPfT0PC4VEC3(&state->yaw, &state->pitch, &state->direction);
        state->trail = 0;
        RynoRocket_Scale__FP4Moby(moby);
    }
    return moby;
}
