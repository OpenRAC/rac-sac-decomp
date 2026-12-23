/* aglPs2RenderFullScreenQuadFill__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a video memory buffer with one colour by drawing a sprite over it.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct sceVif1Packet sceVif1Packet;

typedef union {
    unsigned long long d[2];
    u128 q;
} GifTag;

typedef union {
    struct {
        int x, y;
        unsigned long long z;
    } p;
    u128 q;
} GsVertex;

typedef struct {
    unsigned int address;   /* 0x00 */
    int width;              /* 0x04 */
    int height;             /* 0x08 */
} AglPs2VramBuf;

typedef struct {
    u128 *color;            /* 0x00 */
    unsigned char flags;    /* 0x04 */
    unsigned int depth;     /* 0x08 */
} AglPs2BlitState;

typedef struct {
    char pad_000[0x368];
    int offsetX;            /* 0x368 */
    int offsetY;            /* 0x36C */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;
extern u128 D_FE_00108F60;
extern void aglPs2RenderBeginState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderSetDstState__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(sceVif1Packet *packet, const AglPs2VramBuf *dst, const AglPs2BlitState *state);
extern void aglPs2RenderEndState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void sceVif1PkAlign(sceVif1Packet *packet, int alignment, int fill);
extern void sceVif1PkOpenDirectCode(sceVif1Packet *packet, int flags);
extern void sceVif1PkOpenGifTag(sceVif1Packet *packet, u128 tag);
extern void sceVif1PkAddUpkData128(sceVif1Packet *packet, u128 data);
extern void sceVif1PkCloseGifTag(sceVif1Packet *packet);
extern void sceVif1PkCloseDirectCode(sceVif1Packet *packet);

void aglPs2RenderFullScreenQuadFill__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(sceVif1Packet *packet, const AglPs2VramBuf *dst, const AglPs2BlitState *state)
{
    u128 *color;
    int width;
    int height;

    aglPs2RenderBeginState__FP13sceVif1Packet(packet);
    aglPs2RenderSetDstState__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(packet, dst, state);
    aglPs2RenderEndState__FP13sceVif1Packet(packet);
    color = state->color;
    if (color == 0) {
        color = &D_FE_00108F60;
    }
    sceVif1PkAlign(packet, 2, 3);
    sceVif1PkOpenDirectCode(packet, 0);
    {
        GifTag tag;
        GsVertex vertex;

        tag.d[0] = 0x30A3400000008000LL;
        tag.d[1] = 0x551;
        width = dst->width;
        height = dst->height;
        sceVif1PkOpenGifTag(packet, tag.q);
        sceVif1PkAddUpkData128(packet, *color);
        vertex.p.x = gplatformGlobals.offsetX;
        vertex.p.y = gplatformGlobals.offsetY;
        vertex.p.z = state->depth;
        sceVif1PkAddUpkData128(packet, vertex.q);
        vertex.p.x += width << 4;
        vertex.p.y += height << 4;
        sceVif1PkAddUpkData128(packet, vertex.q);
    }
    sceVif1PkCloseGifTag(packet);
    sceVif1PkCloseDirectCode(packet);
}
