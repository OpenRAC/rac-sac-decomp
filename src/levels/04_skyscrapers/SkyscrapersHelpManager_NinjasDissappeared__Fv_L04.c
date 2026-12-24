/* SkyscrapersHelpManager_NinjasDissappeared__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the help text about the ninjas that disappeared.
 */

extern char D_L04_002C9F18[];
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

void SkyscrapersHelpManager_NinjasDissappeared__Fv(void)
{
    HUDHELP_showHelp__FPCciUibT3(D_L04_002C9F18, -0x159, 0xFFFFFFFFu, 0, 0);
}
