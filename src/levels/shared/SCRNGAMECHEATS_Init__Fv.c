/* SCRNGAMECHEATS_Init__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the cheats screen: takes a map buffer for its menu items, sets the screen
 * up and registers a text streamer target without a buffer.
 * The result of BACKG_TEXTSTREAMER_RegisterTarget is not used.
 */

extern void *GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(int slot);
extern int BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int target, unsigned int set, unsigned char *buffer);
extern void func_L01_0A37D0(void);
extern void *D_L01_00263DE8;

void SCRNGAMECHEATS_Init__Fv(void)
{
    D_L01_00263DE8 = GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(1);
    func_L01_0A37D0();
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(0, 7, 0);
}
