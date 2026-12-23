/* Begin__19RoboJumpFromChamber -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the boss's jump out of its chamber: the player leaves first person and
 * loses the controls, the cut camera takes over and the boss becomes visible.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby Moby;

typedef struct JumpData {
    float time;                             /* 0x00 */
    unsigned char jumping;                  /* 0x04 */
    unsigned char done;                     /* 0x05 */
    char pad_06[0x2];
    VEC3 start;                             /* 0x08 */
    float startHeight;                      /* 0x14 */
    float breakTime;                        /* 0x18 */
} JumpData;

typedef struct BossParams {
    char pad_00[0x40];
    void *camera;                           /* 0x40 */
    Moby *landing;                          /* 0x44 */
    Moby *chamber;                          /* 0x48 */
} BossParams;

typedef struct FinalBossAnim { int unk_00; } FinalBossAnim;

typedef struct BossState {
    char pad_00[0x58];
    FinalBossAnim anim;                     /* 0x58 */
    char pad_5C[0x9C];
    Moby *shield;                           /* 0xF8 */
} BossState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    BossParams *params;                     /* 0x54 */
    BossState *state;                       /* 0x58 */
    char pad_5C[0x8];
    int flags;                              /* 0x64 */
};

typedef struct StateContext {
    char pad_00[0xC];
    JumpData *data;                         /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateContext;

typedef struct RoboJumpFromChamber {
    int unk_00;
    StateContext *context;                  /* 0x04 */
} RoboJumpFromChamber;

typedef struct PLAYER {
    char pad_000[0x264];
    unsigned int abilities;                 /* 0x264 */
    char pad_268[0x444];
    int flags;                              /* 0x6AC */
} PLAYER;

typedef struct PLAYERRef { PLAYER *instance; } PLAYERRef;
extern PLAYERRef g_pActivePlayer;
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);

void Begin__19RoboJumpFromChamber(RoboJumpFromChamber *self)
{
    PLAYER *player = g_pActivePlayer.instance;
    Moby *moby;
    JumpData *data;
    BossParams *params;
    BossState *state;

    player->flags |= 0x20;
    if (FIRSTPERSON_IsActive__FP6PLAYER(player)) {
        FIRSTPERSON_ExitState__FP6PLAYERb(player, 1);
    }
    moby = self->context->moby;
    data = self->context->data;
    params = moby->params;
    state = moby->state;
    data->jumping = 0;
    data->done = 0;
    data->time = 0.0f;
    data->startHeight = self->context->moby->pos.y;
    data->breakTime = 0.0f;
    g_pActivePlayer.instance->abilities &= ~0x8000;
    CONTROLLER_SetActiveContext__FUi(0);
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
        0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera);
    moby->flags &= ~0x20;
    if (state->shield != 0) {
        state->shield->flags &= ~0x20;
    }
}
