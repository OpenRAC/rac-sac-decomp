/* SCRNHELPMENU_SetMenuDataHackery__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears a menu flag on the three levels that need it and sets it on all others.
 */

extern unsigned int G_levelId;
extern unsigned char D_L01_00262654;

void SCRNHELPMENU_SetMenuDataHackery__Fv(void)
{
    switch (G_levelId) {
    case 8:
    case 17:
    case 26:
        D_L01_00262654 = 0;
        break;
    default:
        D_L01_00262654 = 1;
        break;
    }
}
