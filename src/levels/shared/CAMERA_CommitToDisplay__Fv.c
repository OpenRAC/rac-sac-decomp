/* CAMERA_CommitToDisplay__Fv -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes the camera matrix and a projection to the display, then rebuilds
 * the frustum planes with no clip matrices.
 */

extern char g_cam_worldMat[];
extern float D_FE_0013F638;
extern float D_FE_0013F63C;
extern float D_FE_000F00E0;
extern float D_FE_000F00E4;

extern void DISPLAY_SetViewMatrixFromCameraMatrix__FPC7MATRIX4(const void *camera_matrix);
extern void DISPLAY_SetupProjection__Fffff(float fov, float aspect, float near_plane, float far_plane);
extern void DISPLAY_CommitView__Fv(void);
extern void DISPLAY_BuildFrustumPlanes__FP7MATRIX4N20P10ClipPlanes(void *world, void *viewMtx, void *projMtx, void *planes);
extern void DISPLAY_SetVisibilityPlanes__FP10ClipPlanes(void *planes);

void CAMERA_CommitToDisplay__Fv(void)
{
    DISPLAY_SetViewMatrixFromCameraMatrix__FPC7MATRIX4(g_cam_worldMat);
    DISPLAY_SetupProjection__Fffff(D_FE_0013F638, D_FE_0013F63C, D_FE_000F00E0, D_FE_000F00E4);
    DISPLAY_CommitView__Fv();
    DISPLAY_BuildFrustumPlanes__FP7MATRIX4N20P10ClipPlanes(0, 0, 0, 0);
    DISPLAY_SetVisibilityPlanes__FP10ClipPlanes(0);
}
