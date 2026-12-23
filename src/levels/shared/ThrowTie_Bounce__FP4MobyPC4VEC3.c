/* ThrowTie_Bounce__FP4MobyPC4VEC3 -- 1204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the tie off a surface: toward the next target when there is one,
 * otherwise along the reflected direction, and ends it after five bounces.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SoundHandle {
    unsigned int bank;
    unsigned int id;
} SoundHandle;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    struct Moby *moby;              /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct ThrowTieContent {
    PLAYER *player;                 /* 0x000 */
    char pad_004[0x10C];
    VEC3 direction;                 /* 0x110 */
    VEC3 startDirection;            /* 0x11C */
    char pad_128[0xC];
    VEC3 up;                        /* 0x134 */
    VEC3 unk_140;                   /* 0x140 */
    char pad_14C[0xC];
    struct Moby *target;            /* 0x158 */
    char pad_15C[0x68];
    float bounceTime;               /* 0x1C4 */
    char pad_1C8[8];
    unsigned int sound;             /* 0x1D0 */
    char pad_1D4[4];
    unsigned char unk_1D8;          /* 0x1D8 */
    char pad_1D9[2];
    unsigned char bounces;          /* 0x1DB */
    char pad_1DC[1];
    unsigned char generation;       /* 0x1DD */
    char pad_1DE[2];
    unsigned char level;            /* 0x1E0 */
} ThrowTieContent;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    ThrowTieContent *state;         /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
} GadgetData;

typedef struct AudioEventConfig {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    unsigned int unk_10;
    unsigned char unk_14;
} AudioEventConfig;

extern const SoundHandle D_L01_003B0E00[];
extern const AudioEventConfig D_L01_002AE330;
extern const VEC3 g_zeroVec3;

extern float sqrtf(float x);
extern int rand(void);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void ThrowTie_Finished__FP4Moby(Moby *self);
extern Moby *ThrowTie_GetBounceTarget__FP4Moby(Moby *self);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_IsDone__FUi(unsigned int handle);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h,
    float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void VEC_ReflectAndInvert__FP4VEC3PC4VEC3T1(VEC3 *out, const VEC3 *v, const VEC3 *normal);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance,
    CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags,
    int arg7, int arg8, unsigned int arg9);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern void AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos,
    unsigned int e, int f);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void EmitBurst(Moby *self, const ThrowTieContent *state)
{
    if (state->level >= 3)
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x2B, &self->pos);
    else
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0xE, &self->pos);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.53674316e-07f)) {
        float length = sqrtf(lengthSq);
        float inv = 1.0f / length;

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ float RandomFrom(float start, float range)
{
    return rand() * 4.65661287e-10f * range + start;
}

int ThrowTie_Bounce__FP4MobyPC4VEC3(Moby *self, const VEC3 *normal)
{
    ThrowTieContent *state = self->state;
    PLAYER *player = state->player;
    VEC3 reflected;
    VEC3 *direction;
    Moby *target;

    if (state->bounces == 5 || (state->target != 0 && state->target->type->id == 0xFC740AA3)) {
        EmitBurst(self, state);
        ThrowTie_Finished__FP4Moby(self);
        return 1;
    }
    if ((!SOUND_IsHandleValid__FUi(state->sound) || SOUND_IsDone__FUi(state->sound))
        && (state->target == 0 || (state->target->type->id != 0xFD30C5D1
            && state->target->type->id != 0xD1054DAD))) {
        int index = GADGET_GetData__FUi(0xB)->level >= 3 ? 5 : 2;

        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self,
            &D_L01_003B0E00[index], 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    direction = &state->direction;
    VEC_ReflectAndInvert__FP4VEC3PC4VEC3T1(&reflected, direction, normal);
    if (player->pos.y + 0.6f <= self->pos.y && reflected.y > 0.0f)
        reflected.y = -reflected.y;

    target = ThrowTie_GetBounceTarget__FP4Moby(self);
    if (target != 0) {
        AddScaled(direction, (VEC3 *)&target->forward, &reflected, 0.1f);
        Normalize(direction);
        state->target = target;
        CopyVec3(&state->up, (VEC3 *)&target->up);
    } else {
        CollSurfaceInfo info;
        float distance;

        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info,
                &self->pos, &reflected, 10.0f, 0x68, 0, 0, 0)) {
            CopyVec3(direction, &reflected);
            {
                VEC4 up = { 0.0f, 0.0f, 0.0f, 1.0f };

                VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f((VEC3 *)&up, (VEC3 *)&self->up,
                    direction, RandomFrom(-3.14159274f, 6.28318548f));
                CopyVec3(&state->up, (VEC3 *)&up);
            }
            state->target = 0;
        } else if (!state->generation) {
            ThrowTie_Finished__FP4Moby(self);
        }
    }

    CopyVec3(&state->unk_140, &g_zeroVec3);
    if (state->bounceTime >= 0.25f) {
        state->bounceTime = 0.0f;
        state->bounces++;
    }
    CopyVec3(&state->startDirection, &state->direction);
    self->timer = 0.0f;
    state->unk_1D8 = 1;
    EmitBurst(self, state);
    AudioEvent_Create__FffffPC4VEC3Uib(D_L01_002AE330.unk_00, D_L01_002AE330.unk_04,
        D_L01_002AE330.unk_08, D_L01_002AE330.unk_0C, &self->pos, D_L01_002AE330.unk_10,
        D_L01_002AE330.unk_14);
    return 0;
}
