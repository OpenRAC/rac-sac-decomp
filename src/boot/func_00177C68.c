/* func_00177C68 -- 52 bytes.
 *
 * A function of the boot executable at 0x00177C68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * In mode 1 tells whether the memory address of a DMA channel is still below
 * the given address; in any other mode waits until the channel has reached that
 * address, with the given limit on the number of polls, and returns 0.
 */

typedef struct {
    int chcr;                      /* 0x00 */
    char pad_04[0x0C];
    volatile unsigned int madr;    /* 0x10 */
} DmaChannel;

extern void func_00177578(DmaChannel *channel, unsigned int address, int timeout);

int func_00177C68(DmaChannel *channel, unsigned int address, int mode, int timeout)
{
    if (mode == 1)
        return channel->madr < address;
    func_00177578(channel, address, timeout);
    return 0;
}
