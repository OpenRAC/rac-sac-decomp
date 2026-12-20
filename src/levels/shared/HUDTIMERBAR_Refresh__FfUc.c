/* HUDTIMERBAR_Refresh__FfUc -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the timer-bar flag and the timer-bar value into the HUD globals.
 * The value is kept across the visibility query, which is made first.
 */

extern int HUDTIMERBAR_IsShowing__Fv(void);
extern int D_L01_0025CCFC;
extern float D_L01_0025CD00;

void HUDTIMERBAR_Refresh__FfUc(float value, unsigned char flag)
{
    HUDTIMERBAR_IsShowing__Fv();
    D_L01_0025CCFC = flag;
    D_L01_0025CD00 = value;
}
