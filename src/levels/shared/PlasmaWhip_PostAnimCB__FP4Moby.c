/* PlasmaWhip_PostAnimCB__FP4Moby -- 856 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After the whip has been animated: finds the whip's base point, resets the
 * chain when asked to, launches a pending wave and runs the whip simulation,
 * its effects and its collision.
 */

typedef struct Moby Moby;
typedef struct SoundHandle SoundHandle;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct MATRIX4 {
    Vec4 right;                     /* 0x00 */
    Vec4 forward;                   /* 0x10 */
    Vec4 up;                        /* 0x20 */
    Vec4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x00 */
} PLAYER;

typedef struct WhipPoint {
    Vec3 pos;                       /* 0x00 */
    Vec3 vel;                       /* 0x0C */
} WhipPoint;

typedef struct WhipState {
    PLAYER *player;                 /* 0x000 */
    unsigned int flag0 : 1;         /* 0x004 */
    unsigned int flag1 : 1;
    unsigned int resetPoints : 1;
    unsigned int flagRest : 29;
    char pad_008[0x60];
    Vec3 base;                      /* 0x068 */
    WhipPoint points[18];           /* 0x074 */
    char pad_224[0x8C];
    MATRIX4 playerMatrix;           /* 0x2B0 */
    char pad_2F0[0x248];
    float waveTime;                 /* 0x538 */
    int sound;                      /* 0x53C */
    unsigned char mode;             /* 0x540 */
} WhipState;

struct Moby {
    char pad_00[0x58];
    WhipState *state;               /* 0x58 */
};

extern const Vec3 g_zeroVec3;
extern const MATRIX43 g_identityMatrix43;
extern const Vec3 D_L03_002D7978;
extern const SoundHandle D_L03_003DA738;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *mtx, unsigned int bone, int flag, int t);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *out, const MATRIX4 *m, const Vec3 *v);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void PlasmaWhip_GetPlayerTransform__FP4MobyP8MATRIX43(Moby *moby, MATRIX43 *out);
extern Moby *PlasmaWhipWave_Spawn__FP6PLAYERRC18SOUND_ASSET_HANDLE(PLAYER *player, const SoundHandle *sound);
extern Vec3 *PlasmaWhipWave_GetPosArray__FP4Moby(Moby *wave);
extern void PlasmaWhipWave_PosArrayUpdated__FP4Moby(Moby *wave);
extern void PlasmaWhip_UpdateFireSnake__FP4MobyPC4VEC3(Moby *moby, const Vec3 *dir);
extern void PlasmaWhip_UpdateSimulation__FP4MobyPC8MATRIX43PC4VEC3(Moby *moby, const MATRIX43 *m, const Vec3 *dir);
extern void PlasmaWhip_RadicalEffects__FP4Moby(Moby *moby);
extern void PlasmaWhip_UpdateGroundPound__FP4MobyPC4VEC3(Moby *moby, const Vec3 *dir);
extern int PlasmaWhip_IsPlayerWhipping__FP4Moby(Moby *moby);
extern void PlasmaWhip_Collision__FP4Moby(Moby *moby);

static __inline__ void CopyVec3(Vec3 *dst, const Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void AddScaled(Vec3 *dst, const Vec3 *a, const Vec3 *b, float s)
{
    dst->x = a->x + b->x * s;
    dst->y = a->y + b->y * s;
    dst->z = a->z + b->z * s;
}

static __inline__ void CopyMatrix4(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->up.x = src->up.x;
    dst->up.y = src->up.y;
    dst->up.z = src->up.z;
    dst->up.w = src->up.w;
    dst->right.x = src->right.x;
    dst->right.y = src->right.y;
    dst->right.z = src->right.z;
    dst->right.w = src->right.w;
    dst->forward.x = src->forward.x;
    dst->forward.y = src->forward.y;
    dst->forward.z = src->forward.z;
    dst->forward.w = src->forward.w;
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->pos.w = src->pos.w;
}

void PlasmaWhip_PostAnimCB__FP4Moby(Moby *self)
{
    MATRIX4 bone;
    MATRIX43 transform;
    WhipState *state = self->state;
    PLAYER *player = state->player;
    const Vec3 *dir;
    unsigned int i;

    if (state->mode == 3)
        return;
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &bone, 1, 1, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->base, &bone, &D_L03_002D7978);
    if (state->resetPoints) {
        state->resetPoints = 0;
        for (i = 0; i < 18; i++) {
            WhipPoint *point = &state->points[i];

            AddScaled(&point->pos, &state->base, (Vec3 *)&bone.right, i * 0.01f);
            CopyVec3(&point->vel, &g_zeroVec3);
        }
        CopyMatrix4(&state->playerMatrix, &player->matrix);
        transform = g_identityMatrix43;
    } else {
        PlasmaWhip_GetPlayerTransform__FP4MobyP8MATRIX43(self, &transform);
    }
    dir = (Vec3 *)&bone.right;
    if (state->waveTime >= 0.0f && state->waveTime <= MOBY_GetMobyAnimTime__FPC4Moby(self)) {
        Moby *wave;

        state->waveTime = -1.0f;
        wave = PlasmaWhipWave_Spawn__FP6PLAYERRC18SOUND_ASSET_HANDLE(player, &D_L03_003DA738);
        if (wave != 0) {
            Vec3 *out = PlasmaWhipWave_GetPosArray__FP4Moby(wave);
            int j;

            for (j = 0; j < 10; j++)
                CopyVec3(&out[j], &state->points[j + 8].pos);
            PlasmaWhipWave_PosArrayUpdated__FP4Moby(wave);
        }
    }
    PlasmaWhip_UpdateFireSnake__FP4MobyPC4VEC3(self, dir);
    PlasmaWhip_UpdateSimulation__FP4MobyPC8MATRIX43PC4VEC3(self, &transform, dir);
    PlasmaWhip_RadicalEffects__FP4Moby(self);
    PlasmaWhip_UpdateGroundPound__FP4MobyPC4VEC3(self, dir);
    if (PlasmaWhip_IsPlayerWhipping__FP4Moby(self) != 0)
        PlasmaWhip_Collision__FP4Moby(self);
}
