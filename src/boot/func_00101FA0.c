/* func_00101FA0 -- 724 bytes.
 *
 * Copies the three textures of the program and their colour tables to the memory
 * of the graphics chip, and puts the addresses there into the texture registers
 * that are kept with them. Stops at a breakpoint when the packet is larger than
 * its buffer.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Packet {
    unsigned int *current;
    unsigned int *base;
    unsigned int *dmaTag;
    unsigned int *gifTag;
} Packet;

typedef struct Texture {
    int unk_00;
    int size;
    int unk_08;
    int width;
    int height;
    unsigned short bufferWidth;
    unsigned short unk_16;
    unsigned char format;
    char pad_19[7];
    unsigned long clamp;
    unsigned long tex0;
    unsigned long tex1;
    unsigned long alpha;
} Texture;

/* The pixels of each texture lie behind its description. */
#define TEX0_ADDRESS 0x3FFFUL
#define TEX0_TABLE (0x3FFFUL << 37)

extern Texture D_001A2E80;
extern unsigned int D_001A2EC0[];
extern Texture D_001A3EC0;
extern unsigned int D_001A3F00[];
extern Texture D_001A5E10;
extern unsigned int D_001A5E50[];
extern Texture D_001A9E50;
extern unsigned int D_001A9E90[];
extern Texture D_001AA290;
extern unsigned int D_001AA2D0[];
extern Texture D_001AAAD0;
extern unsigned int D_001AAB10[];
extern void *D_00206100;
extern void func_001011F8(void);
extern void func_00177990(void *channel, unsigned int address);
extern void func_00178518(Packet *packet, void *buffer);
extern void func_00178528(Packet *packet);
extern unsigned int *func_00178538(Packet *packet);
extern unsigned int func_00178590(Packet *packet);
extern void func_00178620(Packet *packet, unsigned int code0, unsigned int code1, unsigned int option);
extern void func_00190FE0(int mode);
extern void func_001787A8(Packet *packet, unsigned short address, unsigned char format, unsigned short width,
                          unsigned int *image, unsigned int size, unsigned int x, unsigned int y,
                          unsigned int w, unsigned int h);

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

static __inline__ void Send(Packet *packet, Texture *texture, unsigned int *pixels, int address)
{
    func_001787A8(packet, address, texture->format, texture->bufferWidth, pixels,
                  texture->size, 0, 0, texture->width, texture->height);
}

static __inline__ void SendTable(Packet *packet, Texture *texture, unsigned int *pixels, int address)
{
    func_001787A8(packet, address, texture->format, 1, pixels,
                  texture->size, 0, 0, texture->width, texture->height);
}

static __inline__ void SetAddress(Texture *texture, Texture *table, unsigned long address, unsigned long tableAddress)
{
    texture->tex0 = table->tex0 = (((table->tex0 & ~TEX0_ADDRESS) | address) & ~TEX0_TABLE) | (tableAddress << 37);
}

void func_00101FA0(void)
{
    Packet packet;
    u128 buffer[64];

    Open(&packet, buffer);
    Send(&packet, &D_001A2E80, D_001A2EC0, 0x3800);
    SendTable(&packet, &D_001A3EC0, D_001A3F00, 0x3FF8);
    SetAddress(&D_001A2E80, &D_001A3EC0, 0x3800, 0x3FF8);
    Send(&packet, &D_001A5E10, D_001A5E50, 0x3A00);
    SendTable(&packet, &D_001A9E50, D_001A9E90, 0x3FF4);
    SetAddress(&D_001A5E10, &D_001A9E50, 0x3A00, 0x3FF4);
    Send(&packet, &D_001AA290, D_001AA2D0, 0x3C00);
    SendTable(&packet, &D_001AAAD0, D_001AAB10, 0x3FF0);
    SetAddress(&D_001AA290, &D_001AAAD0, 0x3C00, 0x3FF0);
    func_00178620(&packet, 0, 0, 0);
    func_00178538(&packet);
    if (func_00178590(&packet) >= 64) EeBreak();
    func_00190FE0(0);
    func_00177990(D_00206100, (unsigned int)packet.base & 0x0FFFFFFF);
    func_001011F8();
}
