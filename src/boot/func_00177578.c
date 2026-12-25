/* func_00177578 -- 132 bytes.
 *
 * A function of the boot executable at 0x00177578; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Waits until a DMA channel has reached an address: until its memory address
 * register is not below the limit. After the given number of polls, or 0x1000000
 * when that is 0, it prints a message and pauses the channel, and keeps doing so
 * on every further poll.
 */

struct DmaChannel {
    volatile unsigned int control;      /* 0x00 */
    unsigned int pad_04[3];
    volatile unsigned int address;      /* 0x10 */
};

extern const char D_00203868[]; /* "libdma: sync timeout\n" */
extern void func_00193810(const char *format, ...);
extern int func_00177CA0(struct DmaChannel *channel);

void func_00177578(struct DmaChannel *channel, unsigned int limit, int timeout)
{
    int remaining = 0x1000000;

    if (timeout != 0)
        remaining = timeout;
    while (channel->address < limit) {
        --remaining;
        if (remaining < 0) {
            func_00193810(D_00203868);
            func_00177CA0(channel);
        }
    }
}
