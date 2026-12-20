/* PAUSEMODE_RequestScreen__FUi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Requests a pause screen: clears the flag byte at 0x19, refuses when the
 * screen is already the current one, switches the controller context when
 * the current screen is 1, then records the requested screen and reports
 * that it ran.
 */

typedef struct {
    char pad_00[0x0C];
    int f0C;                    /* 0x0C */
    int f10;                    /* 0x10 */
    char pad_14[0x05];
    unsigned char f19;          /* 0x19 */
} PauseModeData;

extern PauseModeData g_PauseModeData;

extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

int PAUSEMODE_RequestScreen__FUi(unsigned int screen)
{
    g_PauseModeData.f19 = 0;
    if (screen == g_PauseModeData.f0C) {
        return 0;
    }
    if (g_PauseModeData.f0C == 1) {
        CONTROLLER_SetActiveContext__FUi(0x200);
    }
    g_PauseModeData.f10 = screen;
    return 1;
}
