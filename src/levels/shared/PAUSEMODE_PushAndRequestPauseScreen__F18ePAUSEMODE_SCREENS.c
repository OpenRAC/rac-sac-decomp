/* PAUSEMODE_PushAndRequestPauseScreen__F18ePAUSEMODE_SCREENS -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When given a screen, flags the pause data, pushes the current pause screen
 * onto the screen stack and requests the new one; reports whether it ran.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0BB3A8.c.
 */

extern char g_PauseModeData[];

extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);
extern void Push__t5Stack2Z18ePAUSEMODE_SCREENSUi818ePAUSEMODE_SCREENS(void *self, int screen);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int screen);

int PAUSEMODE_PushAndRequestPauseScreen__F18ePAUSEMODE_SCREENS(int screen)
{
    if (screen != 0) {
        g_PauseModeData[0x24] = 1;
        Push__t5Stack2Z18ePAUSEMODE_SCREENSUi818ePAUSEMODE_SCREENS(g_PauseModeData + 0x40,
            PAUSEMODE_GetCurrentPauseScreen__Fv());
        PAUSEMODE_RequestScreen__FUi(screen);
        return 1;
    }
    return 0;
}
