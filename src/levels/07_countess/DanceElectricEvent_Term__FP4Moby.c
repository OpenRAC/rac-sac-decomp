/* DanceElectricEvent_Term__FP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the camera back to its driver when the electric event ends.
 */

struct Moby;

extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);

void DanceElectricEvent_Term__FP4Moby(struct Moby *self)
{
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
        (void *)CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
}
