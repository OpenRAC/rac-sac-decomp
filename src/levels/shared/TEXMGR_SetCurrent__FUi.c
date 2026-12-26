/* TEXMGR_SetCurrent__FUi -- 12 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern unsigned int g_FE_0F64F0;

void TEXMGR_SetCurrent__FUi(unsigned int id)
{
    g_FE_0F64F0 = id;
}
