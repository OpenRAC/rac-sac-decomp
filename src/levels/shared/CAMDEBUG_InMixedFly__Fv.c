/* CAMDEBUG_InMixedFly__Fv -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the update of camera system 1 is the mixed flight one of the
 * debug camera.
 */

typedef void (*CameraUpdate)(void);

extern CameraUpdate CAMERA_GetSystemUpdate__F14CameraSystemID(int system);
extern void func_L01_017AD8(void);

int CAMDEBUG_InMixedFly__Fv(void)
{
    return CAMERA_GetSystemUpdate__F14CameraSystemID(1) == func_L01_017AD8;
}
