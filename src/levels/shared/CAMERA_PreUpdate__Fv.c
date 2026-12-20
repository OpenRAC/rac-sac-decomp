/* CAMERA_PreUpdate__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Camera pre-update: resets the near/far depth pair, clears the
 * updated-this-frame flag, and sets the vertical field of view.
 */

extern float D_FE_000F00E0;
extern float D_FE_000F00E4;
extern char g_cam_updatedThisFrame;
extern void CAMERA_SetFov__Ff(float vertical_fov);

void CAMERA_PreUpdate__Fv(void)
{
    g_cam_updatedThisFrame = 0;
    D_FE_000F00E0 = 1.0f;
    D_FE_000F00E4 = 10000.0f;
    CAMERA_SetFov__Ff(0.549778759f);
}
