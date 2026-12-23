/* sceDmaRecv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for the channel, then starts a chain transfer from the device to
 * memory with a zero word count.
 */

typedef struct {
    struct {
        unsigned int DIR:1, p0:1, MOD:2, ASP:2, TTE:1, TIE:1, STR:1, p1:7, TAG:16;
    } chcr;
    int p04[3];
    unsigned int madr;
    int p14[3];
    unsigned int qwc;
    int p24[3];
    void *tadr;
} sceDmaChan;

extern void func_FE_0C7EE8(sceDmaChan *);

void sceDmaRecv(sceDmaChan *chan)
{
    func_FE_0C7EE8(chan);
    chan->qwc = 0;
    chan->chcr.MOD = 1;
    chan->chcr.DIR = 0;
    chan->chcr.STR = 1;
}
