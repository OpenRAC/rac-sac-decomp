/* SCRN_NOSCREEN_Init__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Installs the three stored callbacks of the empty screen.
 */

extern unsigned char (*D_L01_00263698)(void);
extern void (*D_L01_0026369C)(void);
extern void (*D_L01_002636A0)(void);

extern void SCRN_NOSCREEN_SetCbs__FPFv_bPFv_vT1(unsigned char (*first)(void), void (*second)(void), void (*third)(void));

void SCRN_NOSCREEN_Init__Fv(void)
{
    SCRN_NOSCREEN_SetCbs__FPFv_bPFv_vT1(D_L01_00263698, D_L01_0026369C, D_L01_002636A0);
}
