/* ArenaTeleportTrap_TeleportPlayer__FP4Moby -- 636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the player to a random target of the trap: stops him, takes over the target's matrix
 * and puts the camera back behind him.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    struct TeleportTrapParams *params; /* 0x54 */
    struct TeleportTrapState *state; /* 0x58 */
} Moby;

typedef struct TeleportTrapParams {
    char pad_00[0xD];
    unsigned char numTargets;       /* 0x0D */
    char pad_0E[0x2];
    Moby *targets[4];               /* 0x10 */
} TeleportTrapParams;

typedef struct TeleportTrapState {
    VEC3 pos;                       /* 0x00 */
} TeleportTrapState;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x6C];
    VEC3 velocity;                  /* 0x0AC */
    char pad_0B8[0xE8];
    VEC3 facing;                    /* 0x1A0 */
    VEC3 wantedFacing;              /* 0x1AC */
    char pad_1B8[0xA8];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern int rand(void);
extern float *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CAMDRIVER_RestoreDistance__Fif16CamPropertyBlend(int priority, float weight, int blend);
extern void CAMDRIVER_RestoreHeight__Fif16CamPropertyBlend(int priority, float weight, int blend);
extern void CAMDRIVER_RestoreElevation__Fif16CamPropertyBlend(int priority, float weight, int blend);
extern void CAMDRIVER_RestoreTargetLookUp__Fif16CamPropertyBlend(int priority, float weight, int blend);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC4 *pos, int snap, float weight, void *instance);
extern void CAMDRIVER_SetTargetFacing__FPC4VEC3(const VEC4 *facing);
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(const VEC4 *direction, int priority, float weight, int blend);

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Clear(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

void ArenaTeleportTrap_TeleportPlayer__FP4Moby(Moby *self)
{
    TeleportTrapParams *params = self->params;
    TeleportTrapState *state = self->state;
    Moby *target = params->targets[RandomIndex(params->numTargets)];
    PLAYER *player = g_pActivePlayer;

    Clear(&player->velocity);
    Copy(&player->facing, &target->matrix.forward);
    Copy(&player->wantedFacing, &target->matrix.forward);
    CopyMatrix(&player->matrix, &target->matrix);
    CopyMatrix(&player->moby->matrix, &player->matrix);
    Copy(&state->pos, &target->matrix.pos);

    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    CAMDRIVER_RestoreDistance__Fif16CamPropertyBlend(0, 1.0f, 3);
    CAMDRIVER_RestoreHeight__Fif16CamPropertyBlend(0, 1.0f, 3);
    CAMDRIVER_RestoreElevation__Fif16CamPropertyBlend(0, 1.0f, 3);
    CAMDRIVER_RestoreTargetLookUp__Fif16CamPropertyBlend(0, 1.0f, 3);
    CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&target->matrix.pos, 1, 0.0f, 0);
    CAMDRIVER_SetTargetFacing__FPC4VEC3(&target->matrix.forward);
    CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(&target->matrix.forward, 0, 1.0f, 3);
}
