/* LEVEL_GetZoneCheckPos__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the position of the camera, used to find the current zone, or 0 while
 * the camera has no matrix yet.
 * The camera's update flag is tested a second time when the position is taken.
 */

extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];

/* The camera's world matrix, or 0 before the first update. */
static __inline__ float (*GetCameraMatrix(void))[4]
{
    return g_cam_HasBeenUpdated ? g_cam_worldMat : 0;
}

float *LEVEL_GetZoneCheckPos__Fv(void)
{
    if (GetCameraMatrix() != 0)
        return GetCameraMatrix()[3];
    return 0;
}
