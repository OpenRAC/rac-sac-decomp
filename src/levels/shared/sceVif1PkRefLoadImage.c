/* sceVif1PkRefLoadImage -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the GS transfer registers for an image upload to a VIF1 packet, then
 * references the image data in pieces of at most 0x7FFF quadwords.
 */

typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned int u_long128 __attribute__((mode(TI), aligned(16)));

typedef struct sceVif1Packet sceVif1Packet;

typedef struct GifTagPair {
    u64 word[2];
} GifTagPair;

#define GIF_IMAGE_TAG(nloop, eop) \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)2 << 58))

extern const GifTagPair D_FE_0013E3A8;

extern void sceVif1PkCnt(sceVif1Packet *packet, int flags);
extern void sceVif1PkOpenDirectHLCode(sceVif1Packet *packet, int irq);
extern void sceVif1PkCloseDirectHLCode(sceVif1Packet *packet);
extern void sceVif1PkOpenGifTag(sceVif1Packet *packet, u_long128 tag);
extern void sceVif1PkCloseGifTag(void *value);
extern void sceVif1PkAddGsAD(sceVif1Packet *pkt, int addr, unsigned long long data);
extern void sceVif1PkAlign(sceVif1Packet *packet, int alignment, int fill);
extern void sceVif1PkAddCode(struct sceVif1Packet *packet, u32 code);
extern void *sceVif1PkReserve(struct sceVif1Packet *packet, u32 words);
extern void sceVif1PkRef(void *packet, void *data, unsigned int count, int a3, int t0, int t1);

void sceVif1PkRefLoadImage(sceVif1Packet *packet, unsigned short bp, unsigned char psm,
                           unsigned short bw, unsigned char *image, u32 size,
                           u32 x, u32 y, u32 width, u32 height)
{
    GifTagPair tag = D_FE_0013E3A8;
    u32 count;
    u64 *image_tag;

    sceVif1PkCnt(packet, 0);
    sceVif1PkOpenDirectHLCode(packet, 0);
    sceVif1PkOpenGifTag(packet, *(u_long128 *)&tag);
    sceVif1PkAddGsAD(packet, 0x50, ((u64)bp << 32) | ((u64)bw << 48) | ((u64)psm << 56));
    sceVif1PkAddGsAD(packet, 0x51, ((u64)x << 32) | ((u64)y << 48));
    sceVif1PkAddGsAD(packet, 0x52, (u64)width | ((u64)height << 32));
    sceVif1PkAddGsAD(packet, 0x53, 0);
    sceVif1PkCloseGifTag(packet);
    sceVif1PkCloseDirectHLCode(packet);

    while (size != 0) {
        count = size > 0x7FFF ? 0x7FFF : size;
        sceVif1PkCnt(packet, 0);
        sceVif1PkAlign(packet, 2, 3);
        sceVif1PkAddCode(packet, 0x51000001);
        image_tag = (u64 *)sceVif1PkReserve(packet, 4);
        image_tag[0] = GIF_IMAGE_TAG(count, count == size);
        image_tag[1] = 0;
        sceVif1PkRef(packet, image, count, 0, count | 0x51000000, 0);
        size -= count;
        image += count * 16;
    }
}
