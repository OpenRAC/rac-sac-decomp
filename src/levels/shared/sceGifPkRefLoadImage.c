/* sceGifPkRefLoadImage -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a host-to-local image transfer to a GIF packet: the transfer registers,
 * then the pixels by reference in runs of at most 0x7FFF quadwords.
 */

typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct sceGifPacket {
    unsigned int *pCurrent;         /* 0x00 */
} sceGifPacket;

typedef struct GifTag {
    u64 lo;                         /* 0x00 */
    u64 hi;                         /* 0x08 */
} GifTag;

#define GS_BITBLTBUF 0x50
#define GS_TRXPOS    0x51
#define GS_TRXREG    0x52
#define GS_TRXDIR    0x53

#define GIF_IMAGE 2
#define GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(pre) << 46) | ((u64)(prim) << 47) \
     | ((u64)(flg) << 58) | ((u64)(nreg) << 60))
#define GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u64)(sbp) | ((u64)(sbw) << 16) | ((u64)(spsm) << 24) | ((u64)(dbp) << 32) \
     | ((u64)(dbw) << 48) | ((u64)(dpsm) << 56))
#define GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
    ((u64)(ssax) | ((u64)(ssay) << 16) | ((u64)(dsax) << 32) | ((u64)(dsay) << 48) \
     | ((u64)(dir) << 59))
#define GS_SET_TRXREG(rrw, rrh) ((u64)(rrw) | ((u64)(rrh) << 32))

extern const GifTag D_L01_002D4848;
extern void sceGifPkCnt(sceGifPacket *packet, unsigned int opt1, unsigned int opt2, unsigned int flag);
extern void sceGifPkRef(sceGifPacket *packet, const void *addr, unsigned int size,
                        unsigned int opt1, unsigned int opt2, unsigned int flag);
extern void sceGifPkOpenGifTag(sceGifPacket *packet, u128 tag);
extern void sceGifPkCloseGifTag(sceGifPacket *packet);
extern void sceGifPkAddGsAD(sceGifPacket *packet, unsigned int addr, u64 data);
extern unsigned int *sceGifPkReserve(sceGifPacket *packet, unsigned int words);

void sceGifPkRefLoadImage(sceGifPacket *packet, unsigned short dbp, unsigned char dpsm,
                          unsigned short dbw, const void *image, unsigned int size,
                          unsigned int dsax, unsigned int dsay, unsigned int width,
                          unsigned int height)
{
    GifTag tag = D_L01_002D4848;

    sceGifPkCnt(packet, 0, 0, 0);
    sceGifPkOpenGifTag(packet, *(u128 *)&tag);
    sceGifPkAddGsAD(packet, GS_BITBLTBUF, GS_SET_BITBLTBUF(0, 0, 0, dbp, dbw, dpsm));
    sceGifPkAddGsAD(packet, GS_TRXPOS, GS_SET_TRXPOS(0, 0, dsax, dsay, 0));
    sceGifPkAddGsAD(packet, GS_TRXREG, GS_SET_TRXREG(width, height));
    sceGifPkAddGsAD(packet, GS_TRXDIR, 0);
    sceGifPkCloseGifTag(packet);

    while (size != 0) {
        unsigned int count = size > 0x7FFF ? 0x7FFF : size;
        u64 *words;

        sceGifPkCnt(packet, 0, 0, 0);
        words = (u64 *)sceGifPkReserve(packet, 4);
        words[0] = GIF_SET_TAG(count, count == size, 0, 0, GIF_IMAGE, 0);
        words[1] = 0;
        sceGifPkRef(packet, image, count, 0, 0, 0);
        size -= count;
        image = (const char *)image + count * 16;
    }
}
