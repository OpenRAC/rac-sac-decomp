/* HighStakesGB_FocusCamClankOnce__FP4VEC3 -- 104 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the Clank help line and focuses the camera on a position, then starts
 * a cooldown so that it does not happen again right away.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

extern int D_L15_00259870;
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void HighStakesGB_FocusCam__FP4VEC3(VEC3 *position);

void HighStakesGB_FocusCamClankOnce__FP4VEC3(VEC3 *position)
{
    if (D_L15_00259870 == 0) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x2C);
        HUDHELP_showHelp__FPCciUibT3(0, -0x2C, 0xFFFFFFFF, 1, 0);
        HighStakesGB_FocusCam__FP4VEC3(position);
        D_L15_00259870 = 750;
    }
}
