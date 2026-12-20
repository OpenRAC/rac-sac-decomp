/* SkyscrapersHelpManager_NinjaWave2Spawned__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forgets the second ninja-wave help screen and shows its help text again.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HenchbotShared_TypeInit__FP8MobyType.c.
 */

extern char D_L04_002C9F40[];
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);

void SkyscrapersHelpManager_NinjaWave2Spawned__FP4Moby(void *moby) {
    HUDHELP_ForgetHelpWasShown__Fi(-0x15B);
    HUDHELP_showHelp__FPCciUibT3(D_L04_002C9F40, -0x15B, 0xFFFFFFFFu, 0, 0);
}
