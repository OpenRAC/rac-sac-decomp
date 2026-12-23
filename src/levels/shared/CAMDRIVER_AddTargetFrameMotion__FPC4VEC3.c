/* CAMDRIVER_AddTargetFrameMotion__FPC4VEC3 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a motion to the target motion the camera driver collects for the
 * frame.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CAMDRIVER_Teleport__FPC4VEC3.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

extern VEC3 D_L01_002D5D44;

void CAMDRIVER_AddTargetFrameMotion__FPC4VEC3(const VEC3 *motion)
{
    D_L01_002D5D44.x += motion->x;
    D_L01_002D5D44.y += motion->y;
    D_L01_002D5D44.z += motion->z;
}
