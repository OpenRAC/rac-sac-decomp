/* TIMER_Update__Fv -- 144 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances the game clock by one frame: runs the pending setup, honours a
 * request to drop the elapsed time, then accumulates the timers.
 */

extern unsigned char D_L01_002540FC;
extern unsigned char D_L01_002540FD;
extern int D_L01_0031B688;
extern float D_L01_0031B68C;
extern float D_L01_0031B684;
extern float D_L01_0031B680;
extern float D_L01_0031B690;
extern int D_L01_0031B694;
extern void func_L01_03AA68(void);

void TIMER_Update__Fv(void)
{
    if (D_L01_002540FC) {
        func_L01_03AA68();
    }
    D_L01_0031B688 = 0;
    if (D_L01_002540FD) {
        D_L01_002540FD = 0;
        D_L01_0031B68C = 0.0f;
    }
    D_L01_0031B684 += D_L01_0031B68C;
    D_L01_0031B680 += D_L01_0031B68C;
    D_L01_0031B690 = D_L01_0031B68C * 25.0f;
    D_L01_0031B694++;
}
