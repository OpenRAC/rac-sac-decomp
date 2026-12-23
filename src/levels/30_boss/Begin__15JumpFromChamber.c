/* Begin__15JumpFromChamber -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the boss's jump out of the chamber: resets the jump data, takes control
 * away from the player and hands the camera to the fight.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct SoundHandle SoundHandle;

typedef struct FightParams {
    char pad_00[0x40];
    void *camera;               /* 0x40 */
} FightParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    FightParams *params;        /* 0x54 */
} Moby;

typedef struct JumpData {
    float progress;             /* 0x00 */
    unsigned char jumping;      /* 0x04 */
    unsigned char done;         /* 0x05 */
    char pad_06[2];
    VEC3 start;                 /* 0x08 */
    float startHeight;          /* 0x14 */
    float timer;                /* 0x18 */
} JumpData;

typedef struct StateContext {
    char pad_00[0xC];
    JumpData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct JumpFromChamber {
    void *vtable;               /* 0x00 */
    StateContext *context;      /* 0x04 */
} JumpFromChamber;

typedef struct PLAYER {
    char pad_000[0x264];
    unsigned int abilities;     /* 0x264 */
    char pad_268[0x444];
    unsigned int unk_6AC;       /* 0x6AC */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern SoundHandle G_finalBossFightSoundHandle;

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

void Begin__15JumpFromChamber(JumpFromChamber *self)
{
    PLAYER *player = g_pActivePlayer.player;
    Moby *moby;
    JumpData *data;
    FightParams *params;

    player->unk_6AC |= 0x20;
    if (FIRSTPERSON_IsActive__FP6PLAYER(player)) {
        FIRSTPERSON_ExitState__FP6PLAYERb(player, 1);
    }

    moby = self->context->moby;
    data = self->context->data;
    params = moby->params;
    data->jumping = 0;
    data->done = 0;
    data->progress = 0.0f;
    data->startHeight = self->context->moby->pos.y;
    data->timer = 0.0f;

    g_pActivePlayer.player->abilities &= ~0x8000;
    CONTROLLER_SetActiveContext__FUi(0);
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
        0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &G_finalBossFightSoundHandle, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
