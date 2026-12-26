/* func_00103318 -- 608 bytes.
 *
 * Darkens a rectangle of the screen: sends one black sprite whose transparency
 * comes from the brightness given. Stops at a breakpoint when the packet is
 * larger than its buffer.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Packet {
    unsigned int *current;
    unsigned int *base;
    unsigned int *dmaTag;
    unsigned int *gifTag;
} Packet;

typedef union GifTag {
    unsigned long word[2];
    u128 all;
} GifTag;

typedef struct Color {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
    float q;
} Color;

typedef struct Screen {
    char pad_000[0xC];
    int width;
    int height;
    char pad_014[0x264];
    int offsetX;
    int offsetY;
} Screen;

extern int D_001AAE1C;                  /* place of the rectangle */
extern int D_001AAE20;
extern void *D_00206100;
extern void func_001011F8(void);
extern void sceDmaSend(void *channel, unsigned int address);
extern void func_00178518(Packet *packet, void *buffer);
extern void func_00178528(Packet *packet);
extern unsigned int *sceGifPkTerminate(Packet *packet);
extern unsigned int func_00178590(Packet *packet);
extern void sceGifPkEnd(Packet *packet, unsigned int code0, unsigned int code1, unsigned int option);
extern void func_00190FE0(int mode);
extern void sceGifPkCnt(Packet *packet, unsigned int code0, unsigned int code1, unsigned int option);
extern void sceGifPkOpenGifTag(Packet *packet, u128 tag);
extern void sceGifPkCloseGifTag(Packet *packet);
extern void sceGifPkAddGsData(Packet *packet, unsigned long data);
extern void sceGifPkAddGsAD(Packet *packet, unsigned int address, unsigned long data);

/* Stops at a breakpoint, with the code that the retail holds. */
static __inline__ void EeBreak(void)
{
    __asm__ __volatile__("break 0,1");
}

/* Starts an empty packet in a buffer. */
static __inline__ void Open(Packet *packet, void *buffer)
{
    func_00178518(packet, buffer);
    func_00178528(packet);
}

static __inline__ unsigned long Position(unsigned int x, unsigned int y)
{
    return (unsigned long)x | ((unsigned long)y << 16);
}

void func_00103318(Screen *self, int brightness)
{
    Packet packet;
    u128 buffer[50];
    int width = self->width;
    int height = self->height;
    unsigned char alpha = (unsigned char)~brightness >> 1;
    void *start = buffer;           /* the retail code takes this address before it builds the colour */
    Color color = { 0, 0, 0, alpha, 1.0f };
    GifTag tag;

    Open(&packet, start);
    sceGifPkCnt(&packet, 0, 0, 0);
    tag.word[0] = 0x1000000000008000UL;
    tag.word[1] = 14;
    sceGifPkOpenGifTag(&packet, tag.all);
    sceGifPkAddGsData(&packet, 1);
    sceGifPkAddGsData(&packet, 0x1A);
    sceGifPkAddGsData(&packet, 0x31001);
    sceGifPkAddGsData(&packet, 0x47);
    sceGifPkAddGsAD(&packet, 0x42, 0x44);
    sceGifPkAddGsData(&packet, 0x46);
    sceGifPkAddGsData(&packet, 0);
    sceGifPkAddGsData(&packet, *(unsigned long *)&color);
    sceGifPkAddGsData(&packet, 1);
    sceGifPkAddGsData(&packet, Position((D_001AAE1C << 4) + self->offsetX, (D_001AAE20 << 4) + self->offsetY));
    sceGifPkAddGsData(&packet, 5);
    sceGifPkAddGsData(&packet, Position(((D_001AAE1C + width) << 4) + self->offsetX,
                                    ((D_001AAE20 + height) << 4) + self->offsetY));
    sceGifPkAddGsData(&packet, 5);
    sceGifPkAddGsData(&packet, 0x70000);
    sceGifPkAddGsData(&packet, 0x47);
    sceGifPkCloseGifTag(&packet);
    sceGifPkEnd(&packet, 0, 0, 0);
    sceGifPkTerminate(&packet);
    if (func_00178590(&packet) >= 50) EeBreak();
    func_00190FE0(0);
    sceDmaSend(D_00206100, (unsigned int)packet.base & 0x0FFFFFFF);
    func_001011F8();
}
