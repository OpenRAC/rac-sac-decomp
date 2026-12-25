/* HUD_InitOneLiner__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hides the one-line message and resets its state. The delay of three updates given
 * to the first call is cleared again at the end.
 */

extern unsigned char D_L01_0025CD10;
extern unsigned char D_L01_0025CE80;
extern unsigned char D_L01_0025CE81;
extern int D_L01_0025CD58;
extern int D_L01_0025CD0C;
extern unsigned char D_L01_003A2FD8;
extern unsigned int D_L01_0025CD14;

extern void HUD_HideOneLiner__FUi(unsigned int time);

void HUD_InitOneLiner__Fv(void)
{
    HUD_HideOneLiner__FUi(3);
    D_L01_0025CD10 = 0;
    D_L01_0025CE80 = 1;
    D_L01_0025CE81 = 0;
    D_L01_0025CD58 = 0;
    D_L01_0025CD0C = 0;
    D_L01_003A2FD8 = 0;
    D_L01_0025CD14 = 0;
}
