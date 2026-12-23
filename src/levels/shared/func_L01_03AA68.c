/* func_L01_03AA68 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the timer: the accumulated and elapsed times, the kernel time, the
 * frame counter and the flag that goes with them.
 */

extern float D_L01_0031B680;
extern float D_L01_0031B684;
extern int D_L01_0031B688;
extern float D_L01_0031B68C;
extern float D_L01_0031B690;
extern int D_L01_0031B694;
extern unsigned char D_L01_002540FC;

void func_L01_03AA68(void)
{
    D_L01_0031B680 = 0.0f;
    D_L01_0031B684 = 0.0f;
    D_L01_0031B68C = 0.0f;
    D_L01_0031B690 = 0.0f;
    D_L01_0031B688 = 0;
    D_L01_0031B694 = 0;
    D_L01_002540FC = 0;
}
