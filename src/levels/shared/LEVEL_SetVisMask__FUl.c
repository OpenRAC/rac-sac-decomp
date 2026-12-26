/* LEVEL_SetVisMask__FUl -- 12 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern unsigned long g_vis_mask_L01_24D220;

void LEVEL_SetVisMask__FUl(unsigned long mask)
{
    g_vis_mask_L01_24D220 = mask;
}
