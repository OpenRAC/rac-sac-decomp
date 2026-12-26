/* func_001787A8 -- 448 bytes.
 *
 * A function of the boot executable at 0x001787A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Appends a transfer of an image from main to GS memory: a GIF tag with
 * the four transfer registers (0x50 to 0x53), then one image tag and one
 * reference to the pixels for each run of at most 0x7FFF quadwords. The
 * last run's tag has the end-of-packet bit.
 */

typedef struct Packet {
    unsigned int *current; /* 0x00 */
    unsigned int *base;    /* 0x04 */
    unsigned int *dmaTag;  /* 0x08 */
    unsigned long *gifTag; /* 0x0C */
} Packet;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct TagWords {
    unsigned long d[2];
} TagWords;

typedef union Tag {
    TagWords words;
    u128 all;
} Tag;

extern const TagWords D_002038F8;

extern void sceGifPkCnt(Packet *packet, unsigned int opt1, unsigned int opt2, unsigned int flag);
extern void sceGifPkOpenGifTag(Packet *packet, u128 tag);
extern void sceGifPkCloseGifTag(Packet *packet);
extern void sceGifPkAddGsAD(Packet *packet, unsigned int address, unsigned long data);
extern void func_00178FC0(Packet *packet, unsigned int *address, unsigned int count, unsigned int opt1,
                          unsigned int opt2, unsigned int flag);
extern unsigned int *func_00179058(Packet *packet, unsigned int count);

void func_001787A8(Packet *packet, unsigned short bp, unsigned char psm, unsigned short bw, unsigned int *image,
                   unsigned int size, unsigned int x, unsigned int y, unsigned int w, unsigned int h)
{
    Tag tag;
    unsigned long *imageTag;
    unsigned int count;

    tag.words = D_002038F8;
    sceGifPkCnt(packet, 0, 0, 0);
    sceGifPkOpenGifTag(packet, tag.all);
    sceGifPkAddGsAD(packet, 0x50, ((unsigned long) bp << 32) | ((unsigned long) bw << 48) | ((unsigned long) psm << 56));
    sceGifPkAddGsAD(packet, 0x51, ((unsigned long) x << 32) | ((unsigned long) y << 48));
    sceGifPkAddGsAD(packet, 0x52, (unsigned long) w | ((unsigned long) h << 32));
    sceGifPkAddGsAD(packet, 0x53, 0);
    sceGifPkCloseGifTag(packet);

    while (size != 0) {
        count = size > 0x7FFF ? 0x7FFF : size;
        sceGifPkCnt(packet, 0, 0, 0);
        imageTag = (unsigned long *) func_00179058(packet, 4);
        imageTag[0] = count | (count == size ? 0x0800000000008000UL : 0x0800000000000000UL);
        imageTag[1] = 0;
        func_00178FC0(packet, image, count, 0, 0, 0);
        size -= count;
        image += count * 4;
    }
}
