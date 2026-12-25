/* func_00177C30 -- 56 bytes.
 *
 * A function of the boot executable at 0x00177C30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * In mode 1 tells whether a DMA channel is still running; in any other mode
 * waits until the channel is idle and returns 0.
 */

struct DmaChannel {
    volatile unsigned int control;
};

extern void func_00177508(struct DmaChannel *channel);

int func_00177C30(struct DmaChannel *channel, int mode)
{
    if (mode == 1)
        return (channel->control >> 8) & 1;
    func_00177508(channel);
    return 0;
}
