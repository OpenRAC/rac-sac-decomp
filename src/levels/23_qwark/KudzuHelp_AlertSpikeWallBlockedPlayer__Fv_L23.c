/* KudzuHelp_AlertSpikeWallBlockedPlayer__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forgets the spike-wall help flag, then shows the spike-wall help message.
 */

extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern char D_L23_00242518[];

void KudzuHelp_AlertSpikeWallBlockedPlayer__Fv(void)
{
    HUDHELP_ForgetHelpWasShown__Fi(-0x1DE);
    HUDHELP_showHelp__FPCciUibT3(D_L23_00242518, -0x1DE, 0xFFFFFFFF, 0, 0);
}
