/* PAUSEMODE_Update__Fv -- 248 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one frame of the pause mode in the front end: reads the pads, updates
 * the HUD helpers and the fade behind the menu.
 */

typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
typedef struct tHUDCYCLEFX tHUDCYCLEFX;

extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx[];
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFxUpperLight[];
extern int D_FE_000FB69C;       /* frames left before the fade is refreshed */
extern int D_FE_000FB6A0;       /* screen that holds the fade back */
extern int D_FE_001448EC;       /* current pause screen */
extern float D_FE_000FB698;     /* field of view of the camera */

extern void CONTROLLER_Update__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern void HUDDIAG_Update__FUi(unsigned int value);
extern void HUDDIAG_FadeOverlayUpdate__Fv(void);
extern void HUDFXCYCLE_Update__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_SetColorTargetColor__FUi(unsigned int color);
extern void SOUND_Update__FPC7MATRIX4T0(const MATRIX4 *view, const MATRIX4 *previous);
extern void UPDATE_UpdateNoLcdDimming__Fv(void);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern void FADEOVERLAY_Update__Fv(void);
extern void FADEOVERLAY_Pause_Update__Fv(void);
extern void func_FE_0379C8(void);
extern float CAMERA_GetFov__Fv(void);

void PAUSEMODE_Update__Fv(void)
{
    CONTROLLER_Update__Fv();
    HUDDIAG_Update__FUi(CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4));
    HUDDIAG_FadeOverlayUpdate__Fv();
    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFx);
    HUDFXCYCLE_Update__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFxUpperLight);
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    HUD_SetColorTargetColor__FUi(0xFFFFFFFF);
    SOUND_Update__FPC7MATRIX4T0(0, 0);
    UPDATE_UpdateNoLcdDimming__Fv();
    if (D_FE_000FB69C != 0 && (D_FE_001448EC == 0 || D_FE_001448EC == D_FE_000FB6A0)) {
        D_FE_000FB69C--;
    }
    if (D_FE_000FB69C == 0) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xC0000000, 0x20, 0x20, 2, 0);
    }
    FADEOVERLAY_Update__Fv();
    FADEOVERLAY_Pause_Update__Fv();
    func_FE_0379C8();
    D_FE_000FB698 = CAMERA_GetFov__Fv();
}
