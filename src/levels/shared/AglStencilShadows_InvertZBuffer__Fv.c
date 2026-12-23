/* AglStencilShadows_InvertZBuffer__Fv -- 532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inverts the depth buffer in place by blending it with itself through a
 * full-screen quad.
 */

typedef unsigned int u_long128 __attribute__((mode(TI), aligned(16)));

typedef struct sceVif1Packet sceVif1Packet;

typedef struct AglPs2VramBuf {
    unsigned int base;           /* 0x00 in words */
    unsigned int width;          /* 0x04 */
    unsigned int height;         /* 0x08 */
    unsigned int bitsPerPixel;   /* 0x0C */
    unsigned int bytesPerPixel;  /* 0x10 */
    unsigned int size;           /* 0x14 in words */
    unsigned int format;         /* 0x18 */
} AglPs2VramBuf;

typedef struct AglPs2BlitState {
    const u_long128 *color;  /* 0x00 */
    unsigned char flags;     /* 0x04 */
    char pad_05[3];
    unsigned int depth;      /* 0x08 */
    int field_0C;            /* 0x0C */
    int field_10;            /* 0x10 */
    int field_14;            /* 0x14 */
    int field_18;            /* 0x18 */
} AglPs2BlitState;

typedef struct PlatformGlobals {
    char pad_000[0x34C];
    unsigned int depth;         /* 0x34C */
    char pad_350[0x20];
    AglPs2VramBuf buffers[4];   /* 0x370 */
} PlatformGlobals;

#define VIF1_PACKET ((sceVif1Packet *)0x70000010)

#define GS_ALPHA(a, b, c, d, fix)                                              \
    ((unsigned long)(a) | ((unsigned long)(b) << 2) | ((unsigned long)(c) << 4) | \
     ((unsigned long)(d) << 6) | ((unsigned long)(fix) << 32))
#define GS_TEXA(ta0, aem, ta1) \
    ((unsigned long)(ta0) | ((unsigned long)(aem) << 15) | ((unsigned long)(ta1) << 32))

extern PlatformGlobals gplatformGlobals;
extern const u_long128 D_FE_00109D50;

extern void aglPs2RenderBeginState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(sceVif1Packet *packet, unsigned int state,
                                                        unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(
    sceVif1Packet *packet, const AglPs2VramBuf *dst, const AglPs2VramBuf *src, const AglPs2BlitState *state);

static __inline__ const AglPs2VramBuf *GetBuffer(const PlatformGlobals *globals, int index)
{
    return &globals->buffers[index];
}

static __inline__ unsigned int AtLeastOne(unsigned int value)
{
    unsigned int result = 1;

    if (value != 0) {
        result = value;
    }
    return result;
}

/* Base two logarithm, rounded up. */
static __inline__ unsigned int Log2(unsigned int value)
{
    int bit = 31;
    unsigned int mask = 0x80000000;

    while (!(value & mask) && bit > 0) {
        mask >>= 1;
        bit--;
    }
    return bit + (value > (1U << bit));
}

static __inline__ unsigned long MakeTex0(const AglPs2VramBuf *buf, unsigned long tcc, unsigned long tfx)
{
    unsigned int tbw = AtLeastOne(buf->width >> 6);
    unsigned int tbp = buf->base >> 6;
    unsigned int psm = buf->format;
    unsigned int tw = Log2(buf->width);
    unsigned int th = Log2(buf->height);
    unsigned long tex0 = tbp;

    tex0 |= (unsigned long)tbw << 14;
    tex0 |= (unsigned long)psm << 20;
    tex0 |= (unsigned long)tw << 26;
    tex0 |= (unsigned long)th << 30;
    tex0 |= (tcc << 34) | (tfx << 35);
    return tex0;
}

void AglStencilShadows_InvertZBuffer__Fv(void)
{
    const AglPs2VramBuf *buf = GetBuffer(&gplatformGlobals, 2);
    AglPs2BlitState state;

    aglPs2RenderBeginState__FP13sceVif1Packet(VIF1_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(VIF1_PACKET, 0x42, GS_ALPHA(0, 1, 2, 2, 0x80));
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(VIF1_PACKET, 0x47, 0x31001);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(VIF1_PACKET, 0x3B, GS_TEXA(0x80, 0, 0));
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(VIF1_PACKET, 0x06, MakeTex0(buf, 1, 3));
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(VIF1_PACKET, 0x14, 0);
    aglPs2RenderEndState__FP13sceVif1Packet(VIF1_PACKET);

    state.color = &D_FE_00109D50;
    state.flags = 12;
    state.depth = gplatformGlobals.depth;
    state.field_0C = 0;
    state.field_10 = 0;
    state.field_14 = 0;
    state.field_18 = 0;
    aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(
        VIF1_PACKET, buf, buf, &state);

    aglPs2RenderBeginState__FP13sceVif1Packet(VIF1_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(VIF1_PACKET, 0x3B, GS_TEXA(0x80, 1, 0x80));
    aglPs2RenderEndState__FP13sceVif1Packet(VIF1_PACKET);
}
