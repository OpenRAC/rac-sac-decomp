/* HUD_Update__Fv -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the front end's share of the HUD for one frame: debug screens, a pending
 * reload, dialogs, the pause button and the fade overlay. Returns 0 while the
 * HUD is switched off.
 */

extern unsigned char D_FE_000FB478; /* HUD enabled */
extern unsigned char D_FE_000FB640; /* debug screens enabled */
extern unsigned char D_FE_000FB64C; /* reload requested */

extern void HUD_SetColorTargetColor__FUi(unsigned int color);
extern void HUD_DebugScreens_Update__Fv(void);
extern void PAUSEMODE_UpdateDebounce__Fv(void);
extern void HUD_LoadHud__Fv(void);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void HUDDIAG_Update__FUi(unsigned int buttons);
extern void HUDDIAG_FadeOverlayUpdate__Fv(void);
extern void PAUSEMODE_UpdateRefreshCounters__Fv(void);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void PAUSEMODE_GoIntoRoutedPauseMode__Fb(int routed);
extern void FADEOVERLAY_Update__Fv(void);

int HUD_Update__Fv(void)
{
    unsigned int buttons;

    if (!D_FE_000FB478)
        return 0;

    HUD_SetColorTargetColor__FUi(0xFFFFFFFF);
    if (D_FE_000FB640)
        HUD_DebugScreens_Update__Fv();
    PAUSEMODE_UpdateDebounce__Fv();

    if (D_FE_000FB64C) {
        D_FE_000FB64C = 0;
        HUD_LoadHud__Fv();
    }

    UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(4);
    buttons = CONTROLLER_GetButtonsPressed__FUi(0x1EEE);
    if (!UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        HUDDIAG_Update__FUi(buttons);
        HUDDIAG_FadeOverlayUpdate__Fv();
    }
    PAUSEMODE_UpdateRefreshCounters__Fv();

    if ((buttons & 0x400) && !UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(6)) {
        HUDSOUND_Play__F9eHUDSOUND(6);
        PAUSEMODE_GoIntoRoutedPauseMode__Fb(0);
    }

    FADEOVERLAY_Update__Fv();
    return 1;
}
