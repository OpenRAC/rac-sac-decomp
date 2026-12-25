/* PAUSEMODE_UpdateRefreshCounters__Fv -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the lifetime of the routed entry screen and goes back to the
 * default screen, 3, when it runs out.
 */

typedef struct {
    unsigned int entryScreen;   /* 0x00 */
    char pad_04[0x04];
    int entryScreenCounter;     /* 0x08 */
} PauseModeData;

extern PauseModeData g_PauseModeData;

extern int PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(unsigned int screen);

void PAUSEMODE_UpdateRefreshCounters__Fv(void)
{
    if (g_PauseModeData.entryScreenCounter != 0) {
        if (--g_PauseModeData.entryScreenCounter == 0) {
            PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(3);
        }
    }
}
