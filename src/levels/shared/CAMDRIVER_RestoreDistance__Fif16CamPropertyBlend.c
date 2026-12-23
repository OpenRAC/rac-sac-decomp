/* CAMDRIVER_RestoreDistance__Fif16CamPropertyBlend -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restores the camera distance through the general setter with the fixed
 * value 5.0.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/03_kalidon/LEVEL_03_0039A8.c.
 */

extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(int a, int b, float x, float y);

void CAMDRIVER_RestoreDistance__Fif16CamPropertyBlend(int a, float value, int b)
{
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(a, b, 5.0f, value);
}
