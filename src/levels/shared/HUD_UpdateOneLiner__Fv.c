/* HUD_UpdateOneLiner__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the delay before the next one-liner, then the time left for
 * the one on screen, and hides it when that time runs out.
 */

extern unsigned int D_L01_0025CD14;
extern int D_L01_0025CD0C;

extern void HUD_HideOneLiner__FUi(unsigned int time);

void HUD_UpdateOneLiner__Fv(void)
{
    if (D_L01_0025CD14 != 0) {
        D_L01_0025CD14--;
    }
    if (D_L01_0025CD0C != 0) {
        D_L01_0025CD0C--;
        if (D_L01_0025CD0C == 0) {
            HUD_HideOneLiner__FUi(3);
        }
    }
}
