/* func_00100FC0 -- 148 bytes.
 *
 * A function of the boot executable at 0x00100FC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Resets the DMA controller, sets the tag transfer bit of the DMA channels 0 and
 * 1 and clears it for channel 2, resets the graphics path, the vector units and
 * the video output, and clears a frame buffer with func_00101058. The graphics
 * path is reset a second time after the vector units.
 * The result of func_00177688 is not used.
 */

extern int func_00177688(int mode);
extern void *sceDmaGetChan(unsigned int channel);
extern void func_001761F0(void);
extern void func_001781E8(void);
extern void func_00177D68(void);
extern void sceGsResetGraph(short mode, short inter, short out, short ff);
extern void func_00101058(void);

void func_00100FC0(void)
{
    func_00177688(1);
    *(int *)sceDmaGetChan(2) &= ~0x40;
    *(int *)sceDmaGetChan(0) |= 0x40;
    *(int *)sceDmaGetChan(1) |= 0x40;
    func_001761F0();
    func_001781E8();
    func_00177D68();
    func_001761F0();
    sceGsResetGraph(0, 1, 3, 0);
    func_00101058();
}
