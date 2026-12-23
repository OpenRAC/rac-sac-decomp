/* aglPs2BeginFrame__Fb -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a frame: takes the clear colour from the primary surface, flips to the other
 * packet buffers, resets the packets and builds the frame and depth buffer registers.
 */

typedef struct {
    char pad_00[0x10];
    unsigned char color[4];        /* 0x10 */
} AglRenderSurfaceBase;

typedef struct {
    unsigned int address;          /* 0x00 */
    unsigned int width;            /* 0x04 */
    char pad_08[0x14];
} AglPs2VramBuf;

typedef struct {
    char pad_000[0x180];
    unsigned char clearColor[4];   /* 0x180 */
    char pad_184[0x16C];
    unsigned char fogColor[4];     /* 0x2F0 */
    char pad_2F4[0x3C];
    unsigned int frameFormat;      /* 0x330 */
    char pad_334[0x04];
    unsigned int depthFormat;      /* 0x338 */
    char pad_33C[0x34];
    AglPs2VramBuf frameBuf[2];     /* 0x370 */
    AglPs2VramBuf depthBuf;        /* 0x3A8 */
    char pad_3C4[0x2C];
    unsigned int vifBuffer[2];     /* 0x3F0 */
    char pad_3F8[0x08];
    unsigned int gifBuffer[2];     /* 0x400 */
    char pad_408[0x20];
    unsigned char bufferIndex;     /* 0x428 */
    char pad_429[0x2F];
    unsigned long long frameReg;   /* 0x458 */
    unsigned long long zbufReg;    /* 0x460 */
} PlatformGlobals;

extern AglRenderSurfaceBase *_20AglRenderSurfaceBase$s_pPrimary;
extern PlatformGlobals gplatformGlobals;
extern void sceGifPkInit(void *packet, unsigned int base);
extern void sceGifPkReset(void *packet);
extern void sceVif1PkInit(void *packet, unsigned int base);
extern void sceVif1PkReset(void *packet);
extern void aglPs2VU1ResetVIFRowCol__FP13sceVif1Packet(void *packet);
extern void aglPs2VU1SetGlobals__FP13sceVif1Packet(void *packet);
extern void aglPs2VramInvalidate__Fv(void);

#define GIF_PACKET ((void *)0x70000000)
#define VIF1_PACKET ((void *)0x70000010)

void aglPs2BeginFrame__Fb(int clear)
{
    AglRenderSurfaceBase *surface = _20AglRenderSurfaceBase$s_pPrimary;
    AglPs2VramBuf *frame;
    unsigned int width;

    gplatformGlobals.clearColor[0] = gplatformGlobals.fogColor[0] = surface->color[0];
    gplatformGlobals.clearColor[1] = gplatformGlobals.fogColor[1] = surface->color[1];
    gplatformGlobals.clearColor[2] = gplatformGlobals.fogColor[2] = surface->color[2];
    gplatformGlobals.bufferIndex ^= 1;
    sceGifPkInit(GIF_PACKET, gplatformGlobals.gifBuffer[gplatformGlobals.bufferIndex] | 0x30000000);
    sceGifPkReset(GIF_PACKET);
    sceVif1PkInit(VIF1_PACKET, gplatformGlobals.vifBuffer[gplatformGlobals.bufferIndex] | 0x30000000);
    sceVif1PkReset(VIF1_PACKET);
    aglPs2VU1ResetVIFRowCol__FP13sceVif1Packet(VIF1_PACKET);
    aglPs2VU1SetGlobals__FP13sceVif1Packet(VIF1_PACKET);
    aglPs2VramInvalidate__Fv();
    frame = &gplatformGlobals.frameBuf[1];
    if (gplatformGlobals.bufferIndex == 0) {
        frame = &gplatformGlobals.frameBuf[0];
    }
    width = frame->width >> 6;
    if (width == 0) {
        width = 1;
    }
    gplatformGlobals.frameReg = (unsigned long long)(frame->address >> 11) | (unsigned long long)width << 16 | (unsigned long long)gplatformGlobals.frameFormat << 24;
    gplatformGlobals.zbufReg = (unsigned long long)(gplatformGlobals.depthBuf.address >> 11) | (unsigned long long)gplatformGlobals.depthFormat << 24;
}
