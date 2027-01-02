/* Lvl04LevelEndCutscene_ChangeState__FP4MobyUi -- 816 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Enters a state of the cutscene at the end of the level: each one gives the player its
 * animation, and the first two also blend the camera to their own viewpoint.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct CutsceneParams {
    char pad_00[8];
    MATRIX4 *playerPlace;           /* 0x08 */
    Moby *carSpawner;               /* 0x0C */
    MATRIX4 *camera;                /* 0x10 */
} CutsceneParams;

typedef struct CutsceneState {
    char pad_00[4];
    float delay;                    /* 0x04 */
    unsigned char active;           /* 0x08 */
} CutsceneState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    CutsceneParams *params;         /* 0x54 */
    CutsceneState *state;           /* 0x58 */
    char pad_5C[0x14];
    int timer;                      /* 0x70 */
};

struct State;

typedef struct StateMachine {
    struct State *state;            /* 0x00 */
} StateMachine;

typedef struct PLAYER {
    char pad_00[0x22C];
    Moby *ground;                   /* 0x22C */
    char pad_230[0x30];
    Moby *moby;                     /* 0x260 */
    int abilities;                  /* 0x264 */
    char pad_268[0x84C];
    StateMachine states;            /* 0xAB4 */
    char pad_AB8[0x200];
    int idleState[1];               /* 0xCB8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern char D_L10_003B2AE8[];

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *arg);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int id, MATRIX4 *(*update)(float *, float *, int, void *), void *arg, const MATRIX4 *from, float speed, void *context);
extern void FlyingCarSpawner_Disable__FP4Moby(Moby *moby);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

static __inline__ void OverrideListener(const MATRIX4 *matrix)
{
    g_update_listener_override = 1;
    g_update_listener_overrideMat = *matrix;
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

void Lvl04LevelEndCutscene_ChangeState__FP4MobyUi(Moby *self, unsigned int mode)
{
    PLAYER *player = g_pActivePlayer;
    CutsceneParams *params = self->params;
    CutsceneState *state = self->state;
    const MATRIX4 *from;

    switch (mode) {
    case 1:
        SetActiveState__12StateMachineP5State(&player->states, (struct State *)player->idleState);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0, 0.125f, 0, 1, 0.0f);
        OverrideListener(&self->matrix);
        from = GetCameraMatrix();
        CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self, from,
            -0.25f * (1.0f / 25.0f), D_L10_003B2AE8);
        state->delay = 2.0f;
        state->active = 1;
        FlyingCarSpawner_Disable__FP4Moby(params->carSpawner);
        CONTROLLER_SetActiveContext__FUi(0x200);
        break;
    case 2:
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(player, params->playerPlace);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 4, 0.125f, 0, 1, 0.0f);
        OverrideListener(params->camera);
        from = GetCameraMatrix();
        CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera, from,
            -0.75f * (1.0f / 25.0f), D_L10_003B2AE8);
        player->ground = 0;
        player->abilities &= ~2;
        break;
    case 3:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 5, 0.125f, 0, 1, 0.0f);
        player->abilities |= 2;
        break;
    case 4:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0, 0.125f, 0, 1, 0.0f);
        break;
    }
    self->mode = mode;
    self->timer = 0;
}
