/* PAUSEMODE_IsOkToExit__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pumps the background text streamer, then reports whether the pause menu may
 * exit: an autosave-before-exit must have finished without a memcard busy, and
 * the text streamer must be shut down.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0BB8D0.c.
 */

extern unsigned char D_L01_0025CE8D;

extern void BACKG_TEXTSTREAMER_Update__Fv(void);
extern int PAUSEMODE_MustAutoSaveBeforeExit__Fv(void);
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int busy);
extern int BACKG_TEXTSTREAMER_IsShutDown__Fv(void);

unsigned int PAUSEMODE_IsOkToExit__Fv(void)
{
    unsigned int ok = 1;
    unsigned int r;

    BACKG_TEXTSTREAMER_Update__Fv();
    if (PAUSEMODE_MustAutoSaveBeforeExit__Fv() != 0) {
        ok = (MEMCARDCLIENT_MemcardIsBusy__Fb(1) ^ 1) & 1;
        if (ok != 0) {
            D_L01_0025CE8D = 0;
        }
    }
    r = BACKG_TEXTSTREAMER_IsShutDown__Fv() != 0;
    return ok & r;
}
