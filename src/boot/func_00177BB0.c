/* func_00177BB0 -- 128 bytes.
 *
 * A function of the boot executable at 0x00177BB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts a DMA transfer to memory in interleaved mode: waits for the channel,
 * sets the memory address unless the address register holds all ones, sets the
 * size, selects the mode, clears the direction bit and starts the channel.
 *
 * Adapted from rac-sac-decomp src/boot/func_00177A70.c.
 */

typedef struct {
    unsigned int direction : 1;   /* 0x00 */
    unsigned int reserved : 1;
    unsigned int mode : 2;
    unsigned int stack : 2;
    unsigned int tagTransfer : 1;
    unsigned int tagInterrupt : 1;
    unsigned int start : 1;
    unsigned int : 7;
    unsigned int tag : 16;
    char pad_04[0x0C];
    unsigned int madr;    /* 0x10 */
    char pad_14[0x0C];
    unsigned int qwc;     /* 0x20 */
} DmaChannel;

extern unsigned int func_00177600(void *address);
extern void func_00177508(DmaChannel *channel);

void func_00177BB0(DmaChannel *channel, void *address, int size)
{
    unsigned int madr;

    madr = func_00177600(address);
    func_00177508(channel);
    if (channel->madr != 0xFFFFFFFF)
        channel->madr = madr;
    channel->qwc = size;
    channel->mode = 2;
    channel->direction = 0;
    channel->start = 1;
}
