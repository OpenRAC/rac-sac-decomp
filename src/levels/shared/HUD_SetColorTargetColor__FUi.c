/* HUD_SetColorTargetColor__FUi -- 12 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern unsigned int g_FE_0FB444;

void HUD_SetColorTargetColor__FUi(unsigned int color)
{
    g_FE_0FB444 = color;
}
