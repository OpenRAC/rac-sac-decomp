/* HUDHOLOMONOCLEBATTERY_Update__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the time the battery stays on screen and keeps the visible flag
 * in step with it.
 */

extern unsigned int D_L01_0026A610;
extern int D_L01_0026A608;

void HUDHOLOMONOCLEBATTERY_Update__Fv(void)
{
    if (D_L01_0026A610 != 0) {
        D_L01_0026A610--;
        D_L01_0026A608 = 1;
    } else {
        D_L01_0026A608 = 0;
    }
}
