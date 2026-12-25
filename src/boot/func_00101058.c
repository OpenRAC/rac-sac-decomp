/* func_00101058 -- 416 bytes.
 *
 * A function of the boot executable at 0x00101058; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Clears a frame buffer: builds a packet that sets the primitive mode, the frame
 * buffer, the offset, the scissor area and the pixel test and draws one black
 * sprite, sends it through DMA channel 2 and waits with func_001011F8.
 * The end address that sceGifPkTerminate returns is not used.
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

extern void func_00178518(int *slot, int value);
extern void func_00178528(int *slot);
extern void sceGifPkCnt(GifPacket *packet, int a, int b, int c);
extern void sceGifPkOpenGifTag(GifPacket *packet, u128 tag);
extern void sceGifPkAddGsData(GifPacket *packet, unsigned long long data);
extern void sceGifPkCloseGifTag(GifPacket *packet);
extern void sceGifPkEnd(GifPacket *packet, int a, int b, int c);
extern unsigned int sceGifPkTerminate(GifPacket *packet);
extern void func_00190FE0(int mode);
extern void *func_00177660(unsigned int channel);
extern void func_00177990(void *channel, int address);
extern void func_001011F8(void);

#define ADD_REGISTER(packet, address, data) \
    sceGifPkAddGsData(packet, data);        \
    sceGifPkAddGsData(packet, address)

void func_00101058(void)
{
    GifPacket packet;
    u128 buffer[50];
    GifTag tag;

    func_00178518((int *)&packet, (int)buffer);
    func_00178528((int *)&packet);
    sceGifPkCnt(&packet, 0, 0, 0);
    tag.word[0] = 0x1000000000008000LL;
    tag.word[1] = 14;
    sceGifPkOpenGifTag(&packet, tag.all);
    ADD_REGISTER(&packet, 0x1A, 1);
    ADD_REGISTER(&packet, 0x4C, 0x100000);
    ADD_REGISTER(&packet, 0x18, 0);
    ADD_REGISTER(&packet, 0x40, 0x0400000004000000LL);
    ADD_REGISTER(&packet, 0x47, 0x30000);
    ADD_REGISTER(&packet, 0, 6);
    ADD_REGISTER(&packet, 1, 0x3F80000000000000LL);
    ADD_REGISTER(&packet, 4, 0);
    ADD_REGISTER(&packet, 4, 0x40004000);
    sceGifPkCloseGifTag(&packet);
    sceGifPkEnd(&packet, 0, 0, 0);
    sceGifPkTerminate(&packet);
    func_00190FE0(0);
    func_00177990(func_00177660(2), packet.base & 0x0FFFFFFF);
    func_001011F8();
}
