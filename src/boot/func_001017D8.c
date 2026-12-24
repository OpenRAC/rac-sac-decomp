/* func_001017D8 -- 348 bytes.
 *
 * A function of the boot executable at 0x001017D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds a GIF packet in the scratchpad that sets the initial drawing
 * registers (texture clamping, texture alpha, fog colour, texture flush,
 * blending, colour clamping, frame buffer alpha), sends it through the DMA
 * channel at D_00206100 and calls func_001011F8.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    unsigned int current;   /* 0x00 */
    unsigned int base;      /* 0x04 */
    unsigned int dma_tag;   /* 0x08 */
    unsigned int gif_tag;   /* 0x0C */
} GifPacket;

typedef union {
    unsigned long long word[2];
    u128 all;
} GifTag;

typedef struct DmaChannel DmaChannel;

extern DmaChannel *D_00206100;
extern void func_00178518(int *slot, int value);
extern void func_00178528(int *slot);
extern void sceGifPkOpenGifTag(GifPacket *packet, u128 tag);
extern void sceGifPkAddGsAD(GifPacket *packet, unsigned int address, unsigned long long data);
extern void sceGifPkCloseGifTag(GifPacket *packet);
extern unsigned int sceGifPkTerminate(GifPacket *packet);
extern unsigned int func_00178590(unsigned int *p);
extern void func_001779F8(DmaChannel *channel, void *address, int size);
extern void func_001011F8(void);

void func_001017D8(void)
{
    GifPacket packet;
    GifTag tag;
    void *address;

    tag.word[0] = 0x1000000000008000LL;
    tag.word[1] = 14;
    func_00178518((int *)&packet, 0x70000000);
    func_00178528((int *)&packet);
    sceGifPkOpenGifTag(&packet, tag.all);
    sceGifPkAddGsAD(&packet, 8, 0);
    sceGifPkAddGsAD(&packet, 9, 0);
    sceGifPkAddGsAD(&packet, 59, 0x8000008080LL);
    sceGifPkAddGsAD(&packet, 61, 0xFFFFFF);
    sceGifPkAddGsAD(&packet, 63, 1);
    sceGifPkAddGsAD(&packet, 66, 68);
    sceGifPkAddGsAD(&packet, 67, 68);
    sceGifPkAddGsAD(&packet, 70, 1);
    sceGifPkAddGsAD(&packet, 73, 0);
    sceGifPkAddGsAD(&packet, 74, 0);
    sceGifPkAddGsAD(&packet, 75, 0);
    sceGifPkCloseGifTag(&packet);
    sceGifPkTerminate(&packet);
    address = (void *)((packet.base & 0x3FF0) | 0x80000000);
    func_001779F8(D_00206100, address, func_00178590((unsigned int *)&packet));
    func_001011F8();
}
