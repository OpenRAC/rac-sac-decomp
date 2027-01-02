/* Lvl02StartCam_Update__FP4Mobyf -- 128 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Waits for a button press, then blends from the opening camera to the camera
 * driver and marks the start camera as finished.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

struct MATRIX4;
struct BlendToCameraContext;

extern struct MATRIX4 D_L04_003D3280;
extern struct BlendToCameraContext D_L04_003D1328;

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int buttons);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int system, void (*update)(void), void *data, const struct MATRIX4 *matrix, float rate,
    struct BlendToCameraContext *context);

void Lvl02StartCam_Update__FP4Mobyf(Moby *self, float dt)
{
    if (self->mode == 1)
        return;
    if (self->mode == 0) {
        if (CONTROLLER_GetButtonsPressedWithAnalog__FUi(2)) {
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, &D_L04_003D3280,
                -1.0f / 50.0f, &D_L04_003D1328);
            self->mode = 1;
        }
    }
}
