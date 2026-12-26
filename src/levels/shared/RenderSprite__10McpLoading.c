/* RenderSprite__10McpLoading -- 968 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the bouncing logo of the loading screen, uploads the default texture
 * and draws the logo as one textured sprite.
 */

#define GS_PRIM 0x00
#define GS_RGBAQ 0x01
#define GS_ST 0x02
#define GS_XYZ2 0x05
#define GS_TEX0_1 0x06
#define GS_CLAMP_1 0x08
#define GIF_AD 0x0E
#define GS_TEX1_1 0x14
#define GS_PRMODECONT 0x1A
#define GS_MIPTBP1_1 0x34
#define GS_TEXFLUSH 0x3F
#define GS_TEST_1 0x47

#define GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((unsigned long)(nloop) | ((unsigned long)(eop) << 15) | ((unsigned long)(pre) << 46) | \
     ((unsigned long)(prim) << 47) | ((unsigned long)(flg) << 58) | ((unsigned long)(nreg) << 60))
#define GS_SET_XYZ(x, y, z) ((unsigned long)(x) | ((unsigned long)(y) << 16) | ((unsigned long)(z) << 32))
#define GS_SET_ST(s, t) ((unsigned long)(s) | ((unsigned long)(t) << 32))

#define LOGO_WIDTH 64
#define LOGO_HEIGHT 85

typedef struct AgxTexture {
    unsigned long clamp;            /* 0x00 */
    unsigned long tex0;             /* 0x08 */
    unsigned long tex1;             /* 0x10 */
    unsigned long miptbp1;          /* 0x18 */
    char pad_20[0x58];
} AgxTexture;

typedef struct AglTexture {
    char pad_00[0x38];
    AgxTexture texture;             /* 0x38 */
} AglTexture;

typedef struct McpLoading {
    int initialized;                /* 0x000 */
    unsigned char unk_004;
    unsigned int width;             /* 0x008 */
    unsigned int height;            /* 0x00C */
    char pad_010[0x258];
    unsigned int offsetX;           /* 0x268 */
    unsigned int offsetY;           /* 0x26C */
    char pad_270[0x10];
    AgxTexture texture;             /* 0x280 */
} McpLoading;

typedef struct sceGifPacket {
    unsigned int *pCurrent;         /* 0x0 */
    unsigned int *pBase;            /* 0x4 */
    unsigned int *pDmaTag;          /* 0x8 */
    unsigned int *pGifTag;          /* 0xC */
} sceGifPacket;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union GifTag {
    unsigned long d[2];
    u128 q;
} GifTag;

extern int D_L01_0024D460;          /* logo x */
extern int D_L01_0024D464;          /* logo y */
extern int D_L01_0024D468;          /* x speed */
extern int D_L01_0024D46C;          /* y speed */
extern unsigned long D_L01_0024D458;
extern unsigned int D_L01_003E42B0;
extern void *D_L01_003E42B4;
extern unsigned char _10McpLoading$s_InInterupt;

extern int FlushCache(int operation);
extern int iFlushCache(int operation);
extern int sceGsSyncPath(int mode, int timeout);
extern void sceGifPkInit(sceGifPacket *packet, void *base);
extern void sceGifPkReset(sceGifPacket *packet);
extern void sceGifPkAddGsData(sceGifPacket *packet, unsigned long data);
extern int sceGifPkTerminate(sceGifPacket *packet);
extern void sceGifPkCnt(sceGifPacket *packet, unsigned int opt1, unsigned int opt2, unsigned int pce);
extern void sceGifPkOpenGifTag(sceGifPacket *packet, u128 tag);
extern int sceGifPkCloseGifTag(sceGifPacket *packet);
extern void sceGifPkEnd(sceGifPacket *packet, unsigned int opt1, unsigned int opt2, unsigned int pce);
extern int sceDmaSend(void *channel, void *tag);
extern AglTexture *GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(int type);
extern AgxTexture *__as__10AgxTextureRC10AgxTexture(AgxTexture *self, const AgxTexture *other);
extern void DownloadTexture__10McpLoadingP12sceGifPacketR10AgxTextureRUiT3(McpLoading *self, sceGifPacket *packet, AgxTexture *texture, unsigned int *address, unsigned int *size);

static __inline__ void FlushDataCache(void)
{
    if (_10McpLoading$s_InInterupt) {
        iFlushCache(0);
    } else {
        FlushCache(0);
    }
}

static __inline__ unsigned int FloatBits(float value)
{
    union {
        float f;
        unsigned int u;
    } bits;

    bits.f = value;
    return bits.u;
}

void RenderSprite__10McpLoading(McpLoading *self)
{
    if (GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(0) != 0) {
        sceGifPacket packet;
        unsigned int buffer[256];
        GifTag tag;
        unsigned int address;
        unsigned int size;
        unsigned int low;
        unsigned int high;
        const AgxTexture *source;

        source = &GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(0)->texture;
        __as__10AgxTextureRC10AgxTexture(&self->texture, source);
        D_L01_0024D460 += D_L01_0024D468;
        D_L01_0024D464 += D_L01_0024D46C;
        if (D_L01_0024D460 == 0 || D_L01_0024D460 >= self->width - LOGO_WIDTH) {
            D_L01_0024D468 = -D_L01_0024D468;
        }
        if (D_L01_0024D464 == 0 || D_L01_0024D464 >= self->height - LOGO_HEIGHT) {
            D_L01_0024D46C = -D_L01_0024D46C;
        }
        sceGifPkInit(&packet, buffer);
        sceGifPkReset(&packet);
        address = D_L01_003E42B0;
        size = 0xFFF00;
        DownloadTexture__10McpLoadingP12sceGifPacketR10AgxTextureRUiT3(self, &packet, &self->texture, &address, &size);
        sceGifPkCnt(&packet, 0, 0, 0);
        tag.d[0] = GIF_SET_TAG(0, 1, 0, 0, 0, 1);
        tag.d[1] = GIF_AD;
        sceGifPkOpenGifTag(&packet, tag.q);
        sceGifPkAddGsData(&packet, 1);
        sceGifPkAddGsData(&packet, GS_TEXFLUSH);
        sceGifPkAddGsData(&packet, self->texture.tex0);
        sceGifPkAddGsData(&packet, GS_TEX0_1);
        sceGifPkAddGsData(&packet, self->texture.tex1);
        sceGifPkAddGsData(&packet, GS_TEX1_1);
        sceGifPkAddGsData(&packet, self->texture.clamp);
        sceGifPkAddGsData(&packet, GS_CLAMP_1);
        sceGifPkAddGsData(&packet, self->texture.miptbp1);
        sceGifPkAddGsData(&packet, GS_MIPTBP1_1);
        sceGifPkAddGsData(&packet, 1);
        sceGifPkAddGsData(&packet, GS_PRMODECONT);
        sceGifPkAddGsData(&packet, 0x30000);
        sceGifPkAddGsData(&packet, GS_TEST_1);
        sceGifPkAddGsData(&packet, 0x16);
        sceGifPkAddGsData(&packet, GS_PRIM);
        sceGifPkAddGsData(&packet, D_L01_0024D458);
        sceGifPkAddGsData(&packet, GS_RGBAQ);
        low = FloatBits(0.0f);
        high = FloatBits(1.0f);
        sceGifPkAddGsData(&packet, GS_SET_ST(low, low));
        sceGifPkAddGsData(&packet, GS_ST);
        sceGifPkAddGsData(&packet, GS_SET_XYZ((D_L01_0024D460 << 4) + self->offsetX, (D_L01_0024D464 << 4) + self->offsetY, 0));
        sceGifPkAddGsData(&packet, GS_XYZ2);
        sceGifPkAddGsData(&packet, GS_SET_ST(high, high));
        sceGifPkAddGsData(&packet, GS_ST);
        sceGifPkAddGsData(&packet, GS_SET_XYZ(((D_L01_0024D460 + LOGO_WIDTH) << 4) + self->offsetX, ((D_L01_0024D464 + LOGO_HEIGHT) << 4) + self->offsetY, 0));
        sceGifPkAddGsData(&packet, GS_XYZ2);
        sceGifPkAddGsData(&packet, 0x70000);
        sceGifPkAddGsData(&packet, GS_TEST_1);
        sceGifPkCloseGifTag(&packet);
        sceGifPkEnd(&packet, 0, 0, 0);
        sceGifPkTerminate(&packet);
        FlushDataCache();
        sceDmaSend(D_L01_003E42B4, (void *)((unsigned int)packet.pBase & 0x0FFFFFFF));
        sceGsSyncPath(0, 0);
    }
}
