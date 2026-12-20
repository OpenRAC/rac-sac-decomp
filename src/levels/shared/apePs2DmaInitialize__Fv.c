/* apePs2DmaInitialize__Fv -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the DMA controller and fetches the three DMA channel control
 * registers into the platform globals, setting the channel-enable bit
 * on channels 0 and 1 and clearing it on channel 2.
 */

struct PlatformGlobals {
    char pad_000[0x3E4];
    int *dmaChan2;
    int *dmaChan1;
    int *dmaChan0;
};

extern struct PlatformGlobals gplatformGlobals;
extern void sceDmaReset(int mode);
extern int *sceDmaGetChan(int chan);

void apePs2DmaInitialize__Fv(void)
{
    sceDmaReset(1);
    gplatformGlobals.dmaChan2 = sceDmaGetChan(2);
    *gplatformGlobals.dmaChan2 &= -0x41;
    gplatformGlobals.dmaChan0 = sceDmaGetChan(0);
    *gplatformGlobals.dmaChan0 |= 0x40;
    gplatformGlobals.dmaChan1 = sceDmaGetChan(1);
    *gplatformGlobals.dmaChan1 |= 0x40;
}
