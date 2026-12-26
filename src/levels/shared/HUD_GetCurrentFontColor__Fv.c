/* HUD_GetCurrentFontColor__Fv -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern int *g_fontColor_FE_0FB63C;

int HUD_GetCurrentFontColor__Fv(void)
{
    return *g_fontColor_FE_0FB63C;
}
