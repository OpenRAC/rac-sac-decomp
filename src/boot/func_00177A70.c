/* func_00177A70 -- 116 bytes.
 *
 * A function of the boot executable at 0x00177A70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts a DMA transfer in interleaved mode: waits for the channel, sets the memory
 * address unless the address register holds all ones, sets the size and starts
 * the channel.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceDmaSend.c.
 */

typedef struct {
    int chcr;             /* 0x00 */
    char pad_04[0x0C];
    unsigned int madr;    /* 0x10 */
    char pad_14[0x0C];
    unsigned int qwc;     /* 0x20 */
} DmaChannel;

extern unsigned int func_00177600(void *address);
extern void func_00177508(DmaChannel *channel);

void func_00177A70(DmaChannel *channel, void *address, int size)
{
    unsigned int madr;

    madr = func_00177600(address);
    func_00177508(channel);
    if (channel->madr != 0xFFFFFFFF)
        channel->madr = madr;
    channel->qwc = size;
    channel->chcr = (channel->chcr & ~0xC) | 0x109;
}
