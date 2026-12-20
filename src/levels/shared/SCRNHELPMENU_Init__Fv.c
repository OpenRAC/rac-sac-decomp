/* SCRNHELPMENU_Init__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the help menu data setup, then stores a flag byte in the help menu
 * state: set when the help log is not disabled, cleared otherwise.
 */

extern unsigned char D_L01_002623B8[];
extern unsigned char D_L01_00262724;
extern void SCRNHELPMENU_SetMenuDataHackery__Fv(void);

void SCRNHELPMENU_Init__Fv(void)
{
    SCRNHELPMENU_SetMenuDataHackery__Fv();
    D_L01_002623B8[0xCC] = 1;
    if (D_L01_00262724 != 0)
        D_L01_002623B8[0xCC] = 0;
}
