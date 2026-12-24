/* func_00177508 -- 112 bytes.
 *
 * A function of the boot executable at 0x00177508; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Waits until a DMA channel is idle. After 0x1000000 polls it prints a message
 * and pauses the channel, and keeps doing so on every further poll until the
 * channel stops.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/WaitDma.c.
 */

struct DmaChannel {
    volatile unsigned int control;
};

extern const char D_00203868[];
extern void func_00193810(const char *format, ...);
extern int func_00177CA0(struct DmaChannel *channel);

void func_00177508(struct DmaChannel *channel)
{
    int remaining = 0x1000000;

    if (channel->control & 0x100) {
        do {
            --remaining;
            if (remaining < 0) {
                func_00193810(D_00203868);
                func_00177CA0(channel);
            }
        } while (channel->control & 0x100);
    }
}
