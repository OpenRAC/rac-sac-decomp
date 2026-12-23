/* HUDBOSSBAR_Refresh__FUiffUc -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the boss bar on screen for some frames with new values and a given name.
 */

extern int D_L01_0025CAAC;
extern unsigned int D_L01_0025CAB4;
extern float D_L01_0025CAB8;
extern float D_L01_0025CABC;
extern unsigned char D_L01_0025CB60;
extern unsigned int HUDBOSSBAR_IsShowing__Fv(void);

void HUDBOSSBAR_Refresh__FUiffUc(unsigned int name, float value, float maximum, unsigned char frames)
{
    HUDBOSSBAR_IsShowing__Fv();
    D_L01_0025CAAC = frames;
    D_L01_0025CAB4 = name;
    D_L01_0025CAB8 = value;
    D_L01_0025CABC = maximum;
    D_L01_0025CB60 = 0;
}
