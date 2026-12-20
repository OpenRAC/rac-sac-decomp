/* KudzuHelp_PlayNunSaveMessage__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forgets the nun-save help flag, then shows the nun-save help message.
 */

extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern char D_L23_00242558[];

void KudzuHelp_PlayNunSaveMessage__Fv(void)
{
    HUDHELP_ForgetHelpWasShown__Fi(-0x112);
    HUDHELP_showHelp__FPCciUibT3(D_L23_00242558, -0x112, 0xFFFFFFFF, 0, 0);
}
