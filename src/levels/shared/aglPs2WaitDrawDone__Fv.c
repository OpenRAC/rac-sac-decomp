/* aglPs2WaitDrawDone__Fv -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for the PS2 DMA and GS draw paths to finish, resetting them if the
 * sync reports they were still busy, and logs a warning when the GS path
 * sync result is not the expected value.
 */

extern int apePs2DmaSync__FUii(unsigned int channel, int timeout);
extern int sceGsSyncPath(int mode, int timeout);
extern void sceDmaReset(int mode);
extern void sceGsResetPath(void);
extern void Warn__6ApeLogPCce(const char *fmt, ...);

extern struct PlatformGlobals {
    unsigned char pad_00[0x414];
    int warnArg0;                /* 0x414 */
    int warnArg1;                /* 0x418 */
} gplatformGlobals;

extern char D_FE_0012B460[];

void aglPs2WaitDrawDone__Fv(void)
{
    int ret;
    int sync;
    int done;

    ret = apePs2DmaSync__FUii(1, 0x047868C0);
    if (ret != 0) {
        sync = sceGsSyncPath(0, 0);
        done = 0;
        if (sync != -1) {
            done = ret;
        }
        if (done != 0) {
            return;
        }
    }
    sceDmaReset(1);
    sceGsResetPath();
    Warn__6ApeLogPCce(D_FE_0012B460, gplatformGlobals.warnArg0, gplatformGlobals.warnArg1);
}
