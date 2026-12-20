/* MemCardGameModeUpdate__14MemCardManager -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the memory card game mode: controller and HUD
 * diagnostics, the HUD colors, sound and the fade overlays.
 */

extern void CONTROLLER_Update__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern void HUDDIAG_Update__FUi(unsigned int value);
extern void HUDDIAG_FadeOverlayUpdate__Fv(void);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_SetColorTargetColor__FUi(unsigned int color);
extern void SOUND_Update__FPC7MATRIX4T0(const void *a, const void *b);
extern void FADEOVERLAY_Update__Fv(void);
extern void FADEOVERLAY_Pause_Update__Fv(void);

void MemCardGameModeUpdate__14MemCardManager(void *self)
{
    CONTROLLER_Update__Fv();
    HUDDIAG_Update__FUi(CONTROLLER_GetButtonsPressedWithAnalog__FUi(1));
    HUDDIAG_FadeOverlayUpdate__Fv();
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_SetColorTargetColor__FUi(0xFFFFFFFF);
    SOUND_Update__FPC7MATRIX4T0(0, 0);
    FADEOVERLAY_Update__Fv();
    FADEOVERLAY_Pause_Update__Fv();
}
