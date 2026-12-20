/* KudzuHelp_AlertCannonDestroyed__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forgets the cannon-destroyed help flag, then shows the cannon-destroyed help message.
 */

extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern char D_L23_00242530[];

void KudzuHelp_AlertCannonDestroyed__Fv(void)
{
    HUDHELP_ForgetHelpWasShown__Fi(-0x10C);
    HUDHELP_showHelp__FPCciUibT3(D_L23_00242530, -0x10C, 0xFFFFFFFF, 0, 0);
}
