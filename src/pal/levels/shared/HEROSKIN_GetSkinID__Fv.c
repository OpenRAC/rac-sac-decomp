/* HEROSKIN_GetSkinID__Fv -- 12 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Returns the selected single player skin. Only the European release has this function.
 */

extern int g_heroSkinId_FE_0F4D4C;

int HEROSKIN_GetSkinID__Fv(void)
{
    return g_heroSkinId_FE_0F4D4C;
}
