/* CAMDRIVER_GetFramesSinceInput__Fv -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern int g_frameCount;
extern int g_lastInputFrame_L01_2D5E20;

int CAMDRIVER_GetFramesSinceInput__Fv(void)
{
    return g_frameCount - g_lastInputFrame_L01_2D5E20;
}
