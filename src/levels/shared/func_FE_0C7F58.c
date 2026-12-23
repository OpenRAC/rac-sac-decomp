/* func_FE_0C7F58 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits until the DMA channel's memory address reaches the given one. Once the
 * retry budget is used up, it reports a timeout and pauses the channel.
 */

typedef struct {
    struct {
        unsigned int DIR:1, p0:1, MOD:2, ASP:2, TTE:1, TIE:1, STR:1, p1:7, TAG:16;
    } chcr;
    int p04[3];
    volatile unsigned int madr;
    int p14[3];
    unsigned int qwc;
    int p24[3];
    void *tadr;
} sceDmaChan;

extern const char D_FE_0013E1E8[];
extern int scePrintf(const char *, ...);
extern int sceDmaPause(sceDmaChan *);

void func_FE_0C7F58(sceDmaChan *chan, unsigned int addr, int timeout)
{
    int count = 0x1000000;

    if (timeout != 0) {
        count = timeout;
    }
    while (chan->madr < addr) {
        if (--count < 0) {
            scePrintf(D_FE_0013E1E8);
            sceDmaPause(chan);
        }
    }
}
