/* HUDROUNDCOUNTER_Refresh__FUiUiUiUcPCc -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queries whether the round counter is showing, then stores the new round
 * values, flag and label text in the counter's state.
 */

extern unsigned int D_L01_0025CC30;
extern unsigned int D_L01_0025CC34;
extern unsigned int D_L01_0025CC38;
extern unsigned int D_L01_0025CC3C;
extern const char *D_L01_0025CC44;

extern int HUDROUNDCOUNTER_IsShowing__Fv(void);

void HUDROUNDCOUNTER_Refresh__FUiUiUiUcPCc(unsigned int round, unsigned int current, unsigned int total, unsigned char flag, const char *text)
{
    HUDROUNDCOUNTER_IsShowing__Fv();
    D_L01_0025CC30 = flag;
    D_L01_0025CC38 = current;
    D_L01_0025CC3C = total;
    D_L01_0025CC34 = round;
    D_L01_0025CC44 = text;
}
