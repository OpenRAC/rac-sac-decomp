/* SCRNMENUEXAMPLE_UpateHudDiag__FUi -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the last input from the HUD diagnostic screen and either resets
 * the level and changes level, terminates the diagnostic, or shows the
 * example dialog.
 */

extern unsigned int HUDDIAG_GetLastInput__Fv(void);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void LEVEL_ResetGlobalVars__Fv(void);
extern void UPDATE_ChangeToLevel__Fib(int level, int flag);
extern void SCRNMENUEXAMPLE_ShowDialog__Fv(void);

void SCRNMENUEXAMPLE_UpateHudDiag__FUi(unsigned int arg)
{
    switch (HUDDIAG_GetLastInput__Fv()) {
    case 2:
        HUDDIAG_Terminate__Fb(0);
        break;
    case 1:
        LEVEL_ResetGlobalVars__Fv();
        UPDATE_ChangeToLevel__Fib(0, 1);
        break;
    case 0:
    default:
        SCRNMENUEXAMPLE_ShowDialog__Fv();
        break;
    }
}
