/* CAMERA_SetFovY__Ff -- 12 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern float g_fov_FE_13F63C;

void CAMERA_SetFovY__Ff(float fov)
{
    g_fov_FE_13F63C = fov;
}
