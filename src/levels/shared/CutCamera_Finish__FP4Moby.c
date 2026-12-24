/* CutCamera_Finish__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a cut camera: hands control back, blends or cuts to the player camera
 * and destroys or resets the object. A camera that holds first enters mode 2.
 */

typedef struct BlendToCameraContext BlendToCameraContext;

typedef struct CutCameraParams {
    char pad_00[0x41];
    unsigned char destroy;      /* 0x41 */
    char pad_42[0x10];
    unsigned char blendOut;     /* 0x52 */
    unsigned char hold;         /* 0x53 */
} CutCameraParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x0E];
    CutCameraParams *params;    /* 0x54 */
} Moby;

extern BlendToCameraContext g_cutcam_endblend_context;
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern float *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, void *fn, void *arg, const void *from, float rate, BlendToCameraContext *context);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void CutCamera_Finish__FP4Moby(Moby *moby)
{
    CutCameraParams *params = moby->params;

    CONTROLLER_SetActiveContext__FUi(2);
    if (params->hold && moby->mode != 2) {
        moby->mode = 2;
        return;
    }
    if (params->blendOut) {
        CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, moby, -0.033f, &g_cutcam_endblend_context);
    } else {
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    }
    if (params->destroy) {
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    } else {
        moby->mode = 0;
    }
}
