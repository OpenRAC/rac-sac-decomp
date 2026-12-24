/* KudzuHelp_AlertTentacleSlapped__Fb -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * One time out of four, shows the boss damage help message, unless a help message is
 * already on screen.
 */

extern int rand(void);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern char D_L23_00242540[];

void KudzuHelp_AlertTentacleSlapped__Fb(int slapped)
{
    float chance = rand() * (1.0f / 2147483648.0f);

    if (!HUDHELP_IsHelpShowing__Fv() && chance > 0.75f) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x110);
        HUDHELP_showHelp__FPCciUibT3(D_L23_00242540, -0x110, 0xFFFFFFFF, 0, 0);
    }
}
