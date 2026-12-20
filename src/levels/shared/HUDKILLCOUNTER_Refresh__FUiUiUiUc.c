/* HUDKILLCOUNTER_Refresh__FUiUiUiUc -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queries whether the kill counter is showing, then stores the new values
 * and flag in the counter's state.
 *
 * Adapted from rac-sac-decomp src/levels/shared/HUDROUNDCOUNTER_Refresh__FUiUiUiUcPCc.c.
 */

extern unsigned int D_L01_0025CC10;
extern unsigned int D_L01_0025CC18;
extern unsigned int D_L01_0025CC1C;
extern unsigned int D_L01_0025CC20;

extern int HUDKILLCOUNTER_IsShowing__Fv(void);

void HUDKILLCOUNTER_Refresh__FUiUiUiUc(unsigned int a, unsigned int b, unsigned int c, unsigned char flag)
{
    HUDKILLCOUNTER_IsShowing__Fv();
    D_L01_0025CC10 = flag;
    D_L01_0025CC1C = b;
    D_L01_0025CC20 = c;
    D_L01_0025CC18 = a;
}
