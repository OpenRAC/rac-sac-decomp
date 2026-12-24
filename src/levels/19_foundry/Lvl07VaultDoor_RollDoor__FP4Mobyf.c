/* Lvl07VaultDoor_RollDoor__FP4Mobyf -- 736 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rolls the vault door about its axis by the distance it has moved, squares its
 * matrix up again and starts the rolling sound when it is not playing yet.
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

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;              /* 0x00 */
    unsigned int id;                /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct SoundHandle {
    int value;
} SoundHandle;

typedef struct VaultDoorState {
    char pad_00[0x70];
    int rollSound;                  /* 0x70 */
} VaultDoorState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    VaultDoorState *state;          /* 0x58 */
} Moby;

extern SoundHandle G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE D_L19_003BF188;

extern float floorf(float x);
extern float sqrtf(float x);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int positional, float distance, unsigned char priority, int flag);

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

/* Makes the axes unit length and perpendicular again, keeping forward. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Brings an angle into the range from -pi to pi. */
static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

void Lvl07VaultDoor_RollDoor__FP4Mobyf(Moby *self, float distance)
{
    VaultDoorState *state = self->state;
    MATRIX3 rotation;
    float angle = distance * 0.0756080449f * 6.28318548f;

    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (const VEC3 *)&self->matrix.forward, WrapAngle(angle));
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
    Orthonormalize(&self->matrix);
    if (state->rollSound == G_invalidSoundHandle.value) {
        state->rollSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
            self, &D_L19_003BF188, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
}
