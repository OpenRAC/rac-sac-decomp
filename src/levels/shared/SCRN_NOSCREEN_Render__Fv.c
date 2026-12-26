/* SCRN_NOSCREEN_Render__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the third callback of the empty screen, when one is stored.
 */

extern void (*D_L01_002636A0)(void);

void SCRN_NOSCREEN_Render__Fv(void)
{
    if (D_L01_002636A0) {
        D_L01_002636A0();
    }
}
