/* aglPs2InitGsRegisters__Fv -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the initial values of the GS registers and waits for the transfer to end.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union {
    unsigned long long d[2];
    u128 q;
} GifTag;

typedef struct {
    unsigned int *pCurrent;    /* 0x00 */
    unsigned int *pBase;       /* 0x04 */
    unsigned int *pDmaTag;     /* 0x08 */
    unsigned long *pGifTag;    /* 0x0C */
} sceGifPacket;

typedef struct {
    char pad_000[0x3E4];
    void *gifChannel;          /* 0x3E4 */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;
extern void sceGifPkInit(sceGifPacket *packet, void *base);
extern void sceGifPkReset(sceGifPacket *packet);
extern void sceGifPkOpenGifTag(sceGifPacket *packet, u128 tag);
extern void sceGifPkAddGsAD(sceGifPacket *packet, int addr, unsigned long long data);
extern void sceGifPkCloseGifTag(sceGifPacket *packet);
extern void sceGifPkTerminate(sceGifPacket *packet);
extern int sceGifPkSize(sceGifPacket *packet);
extern int sceDmaSendN(void *channel, unsigned int address, int size);
extern int sceGsSyncPath(int mode, int timeout);

void aglPs2InitGsRegisters__Fv(void)
{
    sceGifPacket packet;
    GifTag tag;

    tag.d[0] = 0x1000000000008000LL;
    tag.d[1] = 0xE;
    sceGifPkInit(&packet, (void *)0x70000000);
    sceGifPkReset(&packet);
    sceGifPkOpenGifTag(&packet, tag.q);
    sceGifPkAddGsAD(&packet, 0x08, 0);
    sceGifPkAddGsAD(&packet, 0x09, 0);
    sceGifPkAddGsAD(&packet, 0x3B, 0x8000008080LL);
    sceGifPkAddGsAD(&packet, 0x3D, 0xFFFFFF);
    sceGifPkAddGsAD(&packet, 0x3F, 1);
    sceGifPkAddGsAD(&packet, 0x42, 0x44);
    sceGifPkAddGsAD(&packet, 0x43, 0x44);
    sceGifPkAddGsAD(&packet, 0x46, 1);
    sceGifPkAddGsAD(&packet, 0x49, 0);
    sceGifPkAddGsAD(&packet, 0x4A, 0);
    sceGifPkAddGsAD(&packet, 0x4B, 0);
    sceGifPkCloseGifTag(&packet);
    sceGifPkTerminate(&packet);
    sceDmaSendN(gplatformGlobals.gifChannel, ((unsigned int)packet.pBase & 0x3FF0) | 0x80000000, sceGifPkSize(&packet));
    sceGsSyncPath(0, 0);
}
