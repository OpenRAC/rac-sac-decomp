/* HUDSNIPERRANGE_Refresh__FfUiUc -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks whether the range display is showing, without using the answer, and
 * stores the time it stays up. The range and the second argument are unused.
 */

extern unsigned int D_L01_0025CC4C;

extern int HUDSNIPERRANGE_IsShowing__Fv(void);

void HUDSNIPERRANGE_Refresh__FfUiUc(float range, unsigned int unused, unsigned char frames)
{
    HUDSNIPERRANGE_IsShowing__Fv();
    D_L01_0025CC4C = frames;
}
