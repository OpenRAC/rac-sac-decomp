/* DanceChefEvent_Term__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the camera back to its driver when the chef event ends and sets the
 * player threshold of the bolts to six.
 */

struct Moby;

extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void Bolt_SetBoltPlayerThreshold__Ff(float distance);

void DanceChefEvent_Term__FP4Moby(struct Moby *self)
{
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
        (void *)CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    Bolt_SetBoltPlayerThreshold__Ff(6.0f);
}
