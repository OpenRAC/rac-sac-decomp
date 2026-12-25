/* DanceSniperEvent_Term__FP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the first camera system back to the default camera driver.
 */

struct Moby;
struct MATRIX4;

typedef struct MATRIX4 *(*CameraUpdate)(float *a, float *b, int id, void *arg);

extern struct MATRIX4 *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdate fn, void *arg);

void DanceSniperEvent_Term__FP4Moby(struct Moby *self)
{
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
}
