/* HUDHELP_RefreshYOffset__FiUi -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern unsigned int g_hudHelpYParam_L01_25CBB4;
extern int g_hudHelpYOffset_L01_25CBB8;

void HUDHELP_RefreshYOffset__FiUi(int yOffset, unsigned int param)
{
    g_hudHelpYParam_L01_25CBB4 = param;
    g_hudHelpYOffset_L01_25CBB8 = yOffset;
}
