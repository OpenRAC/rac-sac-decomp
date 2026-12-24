/* HUD_HideOneLiner__FUi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hides the one-line message, keeps new ones away for the given number of
 * updates, and plays the closing sound if the opening one was played.
 */

extern unsigned int D_L01_0025CD14;
extern int D_L01_0025CD0C;
extern unsigned char D_L01_003A2FD8;
extern unsigned int D_L01_0025CE84;
extern unsigned char D_L01_0025CE80;
extern unsigned char D_L01_0025CE81;
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);

void HUD_HideOneLiner__FUi(unsigned int time)
{
    D_L01_0025CD0C = 0;
    D_L01_003A2FD8 = 0;
    D_L01_0025CE84 = 0;
    D_L01_0025CD14 = time;
    if (D_L01_0025CE81) {
        D_L01_0025CE81 = 0;
        D_L01_0025CE80 = 1;
        HUDSOUND_Play__F9eHUDSOUND(9);
    }
}
