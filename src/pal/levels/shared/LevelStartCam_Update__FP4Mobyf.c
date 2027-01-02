/* LevelStartCam_Update__FP4Mobyf -- 472 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the opening view of the level until a button is pressed, then blends to the
 * camera driver. During the blend the listener can be kept at the camera; when the
 * time is over the start camera is marked as finished.
 * As in the retail code, the listener matrix is copied through a null pointer when
 * the camera has not been updated yet.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

struct BlendToCameraContext;

typedef MATRIX4 *(*CameraUpdate)(float *a, float *b, int id, void *data);

typedef struct LevelStartCamParams {
    float blendTime;                /* 0x00 */
    unsigned char moveListener;     /* 0x04 */
} LevelStartCamParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    LevelStartCamParams *params;    /* 0x54 */
    struct BlendToCameraContext *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;

extern unsigned int CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(unsigned int port);
extern MATRIX4 *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *data);
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *data);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdate update, void *data);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int id, CameraUpdate update, void *data, const MATRIX4 *from, float rate, struct BlendToCameraContext *context);

void LevelStartCam_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    LevelStartCamParams *params = self->params;
    struct BlendToCameraContext *context = self->state;

    if (self->mode == 0) {
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
        self->mode = 1;
    } else if (self->mode == 1) {
        if (CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(2)) {
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, &self->matrix,
                -(1.0f / (params->blendTime * 25.0f)), context);
            self->timer = 0.0f;
            self->mode = 2;
        }
    } else if (self->mode == 2) {
        if (params->moveListener) {
            const MATRIX4 *camera = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;

            g_update_listener_override = 1;
            g_update_listener_overrideMat = *camera;
        }
        self->timer += 1.0f / 25.0f;
        if (self->timer >= params->blendTime) {
            if (params->moveListener) {
                g_update_listener_override = 0;
            }
            self->mode = 3;
            self->flags |= 0x10;
        }
    }
}
