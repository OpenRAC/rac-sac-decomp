/* func_FE_0C7EE8 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits until the DMA channel is no longer busy. Once the retry budget is
 * used up, it reports a timeout and pauses the channel.
 */

typedef struct sceDmaChan {
    volatile unsigned int chcr;     /* 0x00 channel control register */
} sceDmaChan;

extern int scePrintf(const char *, ...);
extern int sceDmaPause(sceDmaChan *d);
extern const char D_FE_0013E1E8[];  /* "libdma: sync timeout\n" */

void func_FE_0C7EE8(sceDmaChan *d)
{
    int count = 0x1000000;

    while (d->chcr & 0x100) {
        if (--count < 0) {
            scePrintf(D_FE_0013E1E8);
            sceDmaPause(d);
        }
    }
}
