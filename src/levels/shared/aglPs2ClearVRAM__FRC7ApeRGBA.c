/* aglPs2ClearVRAM__FRC7ApeRGBA -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the whole video memory: builds a GIF packet that draws one black sprite over
 * a 1024 by 1024 frame at address 0, sends it and waits until it is drawn.
 */

typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct ApeRGBA {
    unsigned char r, g, b, a;       /* 0x00 */
} ApeRGBA;

typedef struct sceGifPacket {
    unsigned int *pCurrent;         /* 0x00 */
    unsigned int *pBase;            /* 0x04 */
    unsigned int *pDmaTag;          /* 0x08 */
    u64 *pGifTag;                   /* 0x0C */
} sceGifPacket;

typedef struct GifTag {
    u64 lo;                         /* 0x00 */
    u64 hi;                         /* 0x08 */
} GifTag;

typedef struct sceDmaChan sceDmaChan;

#define GS_PRIM       0x00
#define GS_RGBAQ      0x01
#define GS_XYZF2      0x04
#define GS_XYOFFSET_1 0x18
#define GS_PRMODECONT 0x1A
#define GS_SCISSOR_1  0x40
#define GS_TEST_1     0x47
#define GS_FRAME_1    0x4C
#define GIF_REG_AD    0xE

#define GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(pre) << 46) | ((u64)(prim) << 47) \
     | ((u64)(flg) << 58) | ((u64)(nreg) << 60))
#define GS_SET_FRAME(fbp, fbw, psm, fbmsk) \
    ((u64)(fbp) | ((u64)(fbw) << 16) | ((u64)(psm) << 24) | ((u64)(fbmsk) << 32))
#define GS_SET_XYOFFSET(ofx, ofy) ((u64)(ofx) | ((u64)(ofy) << 32))
#define GS_SET_SCISSOR(x0, x1, y0, y1) \
    ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))
#define GS_SET_TEST(zte, ztst) (((u64)(zte) << 16) | ((u64)(ztst) << 17))
#define GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define GS_SET_XYZF(x, y, z, f) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32) | ((u64)(f) << 56))

extern sceDmaChan *D_FE_00226904;

extern void sceGifPkInit(sceGifPacket *packet, u128 *buffer);
extern void sceGifPkReset(sceGifPacket *packet);
extern void sceGifPkCnt(sceGifPacket *packet, unsigned int opt1, unsigned int opt2, unsigned int flag);
extern void sceGifPkEnd(sceGifPacket *packet, unsigned int opt1, unsigned int opt2, unsigned int flag);
extern void sceGifPkOpenGifTag(sceGifPacket *packet, u128 tag);
extern void sceGifPkCloseGifTag(sceGifPacket *packet);
extern void sceGifPkAddGsData(sceGifPacket *packet, u64 data);
extern unsigned int *sceGifPkTerminate(sceGifPacket *packet);
extern int FlushCache(int mode);
extern void sceDmaSend(sceDmaChan *channel, void *address);
extern int sceGsSyncPath(int mode, int timeout);

/* One register write: the value, then the register it goes to. */
static __inline__ void AddRegister(sceGifPacket *packet, unsigned int reg, u64 data)
{
    sceGifPkAddGsData(packet, data);
    sceGifPkAddGsData(packet, reg);
}

void aglPs2ClearVRAM__FRC7ApeRGBA(const ApeRGBA *color)
{
    sceGifPacket packet;
    u128 buffer[50];
    GifTag tag;

    sceGifPkInit(&packet, buffer);
    sceGifPkReset(&packet);
    sceGifPkCnt(&packet, 0, 0, 0);
    tag.lo = GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    tag.hi = GIF_REG_AD;
    sceGifPkOpenGifTag(&packet, *(u128 *)&tag);
    AddRegister(&packet, GS_PRMODECONT, 1);
    AddRegister(&packet, GS_FRAME_1, GS_SET_FRAME(0, 16, 0, 0));
    AddRegister(&packet, GS_XYOFFSET_1, GS_SET_XYOFFSET(0, 0));
    AddRegister(&packet, GS_SCISSOR_1, GS_SET_SCISSOR(0, 1024, 0, 1024));
    AddRegister(&packet, GS_TEST_1, GS_SET_TEST(1, 1));
    AddRegister(&packet, GS_PRIM, 6);
    AddRegister(&packet, GS_RGBAQ, GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000));
    AddRegister(&packet, GS_XYZF2, GS_SET_XYZF(0, 0, 0, 0));
    AddRegister(&packet, GS_XYZF2, GS_SET_XYZF(1024 << 4, 1024 << 4, 0, 0));
    sceGifPkCloseGifTag(&packet);
    sceGifPkEnd(&packet, 0, 0, 0);
    sceGifPkTerminate(&packet);

    FlushCache(0);
    sceDmaSend(D_FE_00226904, (void *)((unsigned int)packet.pBase & 0x0FFFFFFF));
    sceGsSyncPath(0, 0);
}
