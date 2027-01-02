/* Level06LabController_MovieBFinishedCB__FPv -- 236 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs when the lab's second movie ends: places the player, opens the doors,
 * starts the enemy wave and blends the camera back to the game.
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
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    VEC4 right;          /* 0x00 */
    VEC4 up;             /* 0x10 */
    VEC3 forward;        /* 0x20 */
    float pad_2C;        /* 0x2C */
    VEC3 pos;            /* 0x30 */
    char pad_3C[0x9];    /* 0x3C */
    unsigned char mode;  /* 0x45 */
    char pad_46[0xE];    /* 0x46 */
    void *params;        /* 0x54 */
    void *state;         /* 0x58 */
} Moby;

typedef struct LinkedParams {
    char pad_00[0xE];
    unsigned char field_0E; /* 0x0E */
} LinkedParams;

typedef struct LabControllerParams {
    char pad_00[0x74];
    Moby *playerSpot;  /* 0x74 */
    char pad_78[0xC];
    Moby *cameraSpot;  /* 0x84 */
    Moby *moby_88;     /* 0x88 */
    Moby *door_8C;     /* 0x8C */
    Moby *door_90;     /* 0x90 */
    char pad_94[0x28];
    Moby *enemyWave;   /* 0xBC */
} LabControllerParams;

typedef struct LabControllerState {
    char pad_00[0x2D];
    unsigned char stage; /* 0x2D */
    char pad_2E[2];
    float timer;         /* 0x30 */
} LabControllerState;

typedef MATRIX4 *(*CameraMatrixCallback)(float *a, float *b, int camera, void *context);

extern Moby *D_L16_00276D58;
extern char D_L16_003BCA10[];
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;

extern void PLAYER_SetPosition__FPC4VEC3(VEC3 *position);
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(VEC3 *d, int a, float f, int blend);
extern void UberDoor_SnapOpen__FP4Moby(Moby *door);
extern void EnemyWave_Start__FP4Mobyb(Moby *wave, int flag);
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int camera, void *context);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int camera, CameraMatrixCallback callback, void *callbackContext, const MATRIX4 *from, float rate, void *blendContext);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

static __inline__ MATRIX4 *GetCameraWorldMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

void Level06LabController_MovieBFinishedCB__FPv(void *context)
{
    Moby *self = D_L16_00276D58;
    LabControllerParams *params = self->params;
    LabControllerState *state = self->state;
    MATRIX4 *cameraMatrix;

    PLAYER_SetPosition__FPC4VEC3(&params->playerSpot->pos);
    CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(&params->cameraSpot->forward, 0, 1.0f, 3);
    ((LinkedParams *)params->moby_88->params)->field_0E = 0;
    params->moby_88->mode = 0;
    UberDoor_SnapOpen__FP4Moby(params->door_8C);
    UberDoor_SnapOpen__FP4Moby(params->door_90);
    state->stage = 4;
    state->timer = 3.0f;
    EnemyWave_Start__FP4Mobyb(params->enemyWave, 0);
    cameraMatrix = GetCameraWorldMatrix();
    CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
        0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->cameraSpot, cameraMatrix,
        -1.0f / (0.5f * 25.0f), D_L16_003BCA10);
    CONTROLLER_SetActiveContext__FUi(0x1000);
}
