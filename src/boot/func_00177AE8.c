/* func_00177AE8 -- 72 bytes.
 *
 * A function of the boot executable at 0x00177AE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Waits until a DMA channel is idle, sets its transfer count to 0 and starts it
 * in chain mode, in the direction to memory.
 */

struct DmaChannel {
    int control;       /* 0x00 */
    unsigned int pad_04[7];
    unsigned int count;         /* 0x20 */
};

extern void func_00177508(struct DmaChannel *channel);

void func_00177AE8(struct DmaChannel *channel)
{
    func_00177508(channel);
    channel->count = 0;
    channel->control = (((channel->control & ~0xC) | 4) & ~1) | 0x100;
}
