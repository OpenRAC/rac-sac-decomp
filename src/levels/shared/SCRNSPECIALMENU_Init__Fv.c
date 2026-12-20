/* SCRNSPECIALMENU_Init__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the special menu data setup, then stores a flag byte in the special
 * menu state: set when the skins are not disabled, cleared otherwise.
 */

extern unsigned char D_L01_00263898[];
extern unsigned char D_L01_00263894;
extern void SCRNSPECIALMENU_SetMenuDataHackery__Fv(void);

void SCRNSPECIALMENU_Init__Fv(void)
{
    SCRNSPECIALMENU_SetMenuDataHackery__Fv();
    D_L01_00263898[0xCC] = 1;
    if (D_L01_00263894 != 0)
        D_L01_00263898[0xCC] = 0;
}
