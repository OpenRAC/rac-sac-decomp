/* PAUSEMODE_InitAtGameResetData__Fv -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the pause-mode entry screen, clears the global pause-mode state
 * words and flags, then resets the pause screen stack.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0BB5D8.c.
 */

struct PauseModeData {
    char pad_00[0x04];
    int w04;                    /* 0x04 */
    int w08;                    /* 0x08 */
    int w0c;                    /* 0x0C */
    int w10;                    /* 0x10 */
    int w14;                    /* 0x14 */
    unsigned char b18;          /* 0x18 */
    unsigned char b19;          /* 0x19 */
    char pad_1a[2];
    int w1c;                    /* 0x1C */
    int w20;                    /* 0x20 */
};

extern struct PauseModeData g_PauseModeData;
extern int PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(unsigned int v);
extern void PAUSEMODE_ResetPauseStack__Fv(void);

void PAUSEMODE_InitAtGameResetData__Fv(void)
{
    struct PauseModeData *d;

    PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(3);
    d = &g_PauseModeData;
    d->w08 = 0;
    d->w0c = 0;
    d->w14 = 0;
    d->w10 = 0;
    d->w04 = 0;
    d->b18 = 0;
    d->b19 = 0;
    d->w1c = 0;
    d->w20 = 0;
    PAUSEMODE_ResetPauseStack__Fv();
}
