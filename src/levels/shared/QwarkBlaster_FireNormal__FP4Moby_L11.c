/* QwarkBlaster_FireNormal__FP4Moby -- 684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires one bolt of Qwark's blaster: at the current target, or without one
 * straight ahead of its owner or of the camera, and plays the shot sound.
 * The retail code also tests twice whether the camera has been updated.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 forward;                           /* 0x020 */
    char pad_02C[0x238];
    unsigned int unk_264_0 : 20;            /* 0x264 */
    unsigned int unk_264_20 : 1;
    unsigned int unk_264_21 : 11;
} PLAYER;

typedef struct Reticle { char pad_00[0x28]; } Reticle;

typedef struct BlasterState {
    PLAYER *owner;                          /* 0x00 */
    int cooldown;                           /* 0x04 */
    Reticle reticle;                        /* 0x08 */
    struct Moby *target;                    /* 0x30 */
    unsigned char unk_34;                   /* 0x34 */
} BlasterState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char unk_47;                   /* 0x47 */
    char pad_48[0x10];
    BlasterState *state;                    /* 0x58 */
} Moby;

typedef struct MATRIX4 {
    VEC3 left; float leftW;                 /* 0x00 */
    VEC3 up; float upW;                     /* 0x10 */
    VEC3 at; float atW;                     /* 0x20 */
    VEC3 pos; float posW;                   /* 0x30 */
} MATRIX4;

extern unsigned char D_L11_0028557C;
extern const VEC3 D_L11_002C6B98;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern const VEC3 G_AtVector;

extern float sqrtf(float x);
extern const void *QWARK_GetSound__F10QwarkSound(int id);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const void *sound, float volume, float pitch, int a, float distance, unsigned char b, int c);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *out, int a, int b);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const Moby *matrix, const VEC3 *v);
extern void QwarkBlaster_CreateProjectile__FPC4VEC3T0(const VEC3 *pos, const VEC3 *dir);

static __inline__ const MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Makes v a unit vector and returns its old length (0 if it is too short). */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

/* Makes the flat vector v a unit vector; one that is too short becomes the fallback. */
static __inline__ void NormalizeFlatOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSq = v->x * v->x + v->z * v->z;

    if (lengthSq < 9.53674316e-07f) {
        v->x = fallback->x;
        v->z = fallback->z;
    } else {
        float length = sqrtf(lengthSq);
        float scale =
            1.0f / length;

        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

void QwarkBlaster_FireNormal__FP4Moby(Moby *self)
{
    BlasterState *state = self->state;

    if (self->phase == 0) {
        VEC3 dir;
        VEC4 pos __attribute__((aligned(16)));
        const void *sound = QWARK_GetSound__F10QwarkSound(0);

        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, sound, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        if (D_L11_0028557C) {
            state->cooldown = 10;
        } else {
            state->cooldown = 19;
        }
        state->unk_34 = 0;
        if (state->target == 0) {
            const PLAYER *owner = state->owner;

            Copy(&dir, &owner->forward);
            if (owner->unk_264_20) {
                const MATRIX4 *camera = CameraMatrix() ? CameraMatrix() : &g_identityMatrix;

                dir.x = camera->at.x;
                dir.z = camera->at.z;
                dir.y = 0.0f;
                NormalizeFlatOr(&dir, &G_AtVector);
            }
        } else {
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(state->target, &pos, 1, 0);
            Subtract(&dir, (const VEC3 *)&pos, &self->pos);
            Normalize(&dir);
        }
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&pos, self, &D_L11_002C6B98);
        QwarkBlaster_CreateProjectile__FPC4VEC3T0((const VEC3 *)&pos, &dir);
        self->mode = 4;
    }
}
