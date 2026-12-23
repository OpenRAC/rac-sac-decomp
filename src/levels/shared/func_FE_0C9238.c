/* func_FE_0C9238 -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the actuator request of a pad slot to the server's buffer by DMA, unless
 * the previous transfer is still running. Returns 1 when the transfer was queued.
 */

typedef struct {
    int count;                          /* 0x00 */
    unsigned char unk_04[0x1C];
} PadActRequest;

typedef struct {
    void *frames;                       /* 0x00 */
    PadActRequest *request;             /* 0x04 */
    unsigned int serverBuffer;          /* 0x08 */
    unsigned int dmaId;                 /* 0x0C */
    int open;                           /* 0x10 */
    int field_14;                       /* 0x14 */
    int field_18;                       /* 0x18 */
} PadSlot;

typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;

extern int D_FE_0010A84C;
extern const char D_FE_0013E2C8[];
extern PadSlot D_FE_00252010[2][4];

extern int sceSifDmaStat(unsigned int id);
extern unsigned int sceSifSetDma(sceSifDmaData *sdd, int len);
extern void SyncDCache(void *begin, void *end);
extern int scePrintf(const char *, ...);

int func_FE_0C9238(int port, int slot)
{
    sceSifDmaData dma[16];
    PadActRequest *request = D_FE_00252010[port][slot].request;
    int count;
    unsigned int addr;
    unsigned int id;

    if (D_FE_00252010[port][slot].dmaId != 0) {
        if (sceSifDmaStat(D_FE_00252010[port][slot].dmaId) >= 0) {
            if (D_FE_0010A84C != 0) {
                scePrintf(D_FE_0013E2C8);
            }
            return 0;
        }
    }
    count = request->count + 1;
    addr = D_FE_00252010[port][slot].serverBuffer + (count & 1) * 0x20;
    request->count = count;
    SyncDCache(request, (unsigned char *)request + 0x1F);
    dma[0].addr = addr;
    dma[0].data = (unsigned int)request;
    dma[0].size = 0x20;
    dma[0].mode = 0;
    id = sceSifSetDma(dma, 1);
    if (id == 0) {
        if (D_FE_0010A84C != 0) {
            scePrintf(D_FE_0013E2C8);
        }
        return 0;
    }
    D_FE_00252010[port][slot].dmaId = id;
    return 1;
}
