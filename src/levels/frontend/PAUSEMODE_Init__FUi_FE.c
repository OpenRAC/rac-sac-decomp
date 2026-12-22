/* PAUSEMODE_Init__FUi -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the pause mode: remembers the previous mode, resets the cursor effects and
 * backs up the settings. In a level it also saves the camera and player state for the
 * menu, hides the game HUD and silences the sound.
 */

typedef struct PauseModeData {
    int mode;                               /* 0x00 */
    int previousMode;                       /* 0x04 */
    int w08;
    int w0C;
    unsigned int argument;                  /* 0x10 */
    int w14;
    unsigned char b18;
    unsigned char closing;                  /* 0x19 */
    char pad_01A[0x66];
    int gadget;                             /* 0x80 */
} PauseModeData;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;
extern PauseModeData g_PauseModeData;
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx[];
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFxUpperLight[];
extern void HUDFXCYCLE_Reset__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void func_FE_037968(void);
extern void func_FE_037A28(void);
extern void GLOBALVARS_RestoreGameToTempSettings__Fv(void);

void PAUSEMODE_Init__FUi(unsigned int argument)
{
    g_PauseModeData.previousMode = g_PauseModeData.mode;
    g_PauseModeData.closing = 0;
    HUDFXCYCLE_Reset__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFx);
    HUDFXCYCLE_Reset__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFxUpperLight);
    g_PauseModeData.argument = argument;
    func_FE_037968();
    func_FE_037A28();
    GLOBALVARS_RestoreGameToTempSettings__Fv();
}
