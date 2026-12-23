/* SCRNCINEMATICS_Init__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the cinematics screen: takes the map buffer for the text streamer and turns the
 * screen effects off, after saving their state.
 */

extern void *D_L01_00265470;

extern void *GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(int slot);
extern void func_L01_0A6CD8(void);
extern void BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int slot, unsigned int format, unsigned char *target);
extern void RENDEREFFECT_SaveScreenEffectsState__Fv(void);
extern void RENDEREFFECT_DisableScreenEffects__Fv(void);

void SCRNCINEMATICS_Init__Fv(void)
{
    D_L01_00265470 = GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(1);
    func_L01_0A6CD8();
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(0, 5, 0);
    RENDEREFFECT_SaveScreenEffectsState__Fv();
    RENDEREFFECT_DisableScreenEffects__Fv();
}
