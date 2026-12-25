/* HUDHELP_Init__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts the help display down, clears the current help and enables it.
 */

extern int D_L01_0025CB98;
extern unsigned char D_L01_0025CB96;

extern void HUDHELP_Terminate__Fv(void);

void HUDHELP_Init__Fv(void)
{
    HUDHELP_Terminate__Fv();
    D_L01_0025CB98 = 0;
    D_L01_0025CB96 = 1;
}
