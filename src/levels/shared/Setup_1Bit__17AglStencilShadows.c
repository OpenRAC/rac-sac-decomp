/* Setup_1Bit__17AglStencilShadows -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the shadow pass that counts in the alpha bit of the frame buffer:
 * clears that bit with a full screen quad, then sets the depth test.
 */

struct AglStencilShadows;
struct sceVif1Packet;

/* A frame, depth or texture buffer in video memory. */
typedef struct AglPs2VramBuf {
    unsigned int address;           /* 0x00, in words */
    unsigned int width;             /* 0x04 */
    unsigned int height;            /* 0x08 */
    int format;                     /* 0x0C */
    unsigned int bytesPerPixel;     /* 0x10 */
    unsigned int size;              /* 0x14, in words */
    int widthShift;                 /* 0x18 */
} AglPs2VramBuf;

typedef struct AglPs2BlitState {
    const int *color;               /* 0x00 */
    unsigned char flags;            /* 0x04 */
    int mode;                       /* 0x08 */
    int field_0C;                   /* 0x0C */
    int field_10;                   /* 0x10 */
    int field_14;                   /* 0x14 */
    int field_18;                   /* 0x18 */
} AglPs2BlitState;

typedef struct PlatformGlobals {
    char pad_000[0x34C];
    int blitMode;                   /* 0x34C */
    char pad_350[0x20];
    AglPs2VramBuf buffers[2];       /* 0x370 */
    char pad_3A8[0x80];
    unsigned char backBuffer;       /* 0x428 */
    char pad_429[0x2F];
    unsigned long frame;            /* 0x458 */
} PlatformGlobals;

/* The packet under construction lives in the scratchpad. */
#define RENDER_PACKET ((struct sceVif1Packet *)0x70000010)

extern PlatformGlobals gplatformGlobals;
extern AglPs2VramBuf D_FE_00226AE0;
extern const int D_FE_00109D00[4];

extern void aglPs2RenderBeginState__FP13sceVif1Packet(struct sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(struct sceVif1Packet *packet,
                                                        unsigned int state, unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(struct sceVif1Packet *packet);
extern void aglPs2RenderFullScreenQuadFill__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(
    struct sceVif1Packet *packet, const AglPs2VramBuf *target, const AglPs2BlitState *state);

static __inline__ void InitBlitState(AglPs2BlitState *state, const int *color, unsigned char flags,
                                     int mode)
{
    state->color = color;
    state->flags = flags;
    state->mode = mode;
    state->field_0C = 0;
    state->field_10 = 0;
    state->field_14 = 0;
    state->field_18 = 0;
}

/* Frame register value for the same buffer with another write mask. */
static __inline__ unsigned long SetFrameMask(unsigned long frame, unsigned long mask)
{
    unsigned long value = frame & 0x1FF;

    value |= frame & 0x3F0000;
    value |= frame & 0x3F000000;
    value |= mask << 32;
    return value;
}

void Setup_1Bit__17AglStencilShadows(struct AglStencilShadows *self)
{
    AglPs2BlitState state;

    aglPs2RenderBeginState__FP13sceVif1Packet(RENDER_PACKET);
    /* The frame buffer with everything but the top alpha bit masked. */
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(
        RENDER_PACKET, 0x4C,
        SetFrameMask(gplatformGlobals.frame, 0x7FFFFFFF));
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(RENDER_PACKET, 0x47, 0x31001);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(RENDER_PACKET, 0x42, 0x8000000064UL);
    aglPs2RenderEndState__FP13sceVif1Packet(RENDER_PACKET);
    InitBlitState(&state, D_FE_00109D00, 2, gplatformGlobals.blitMode);
    aglPs2RenderFullScreenQuadFill__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(
        RENDER_PACKET, &D_FE_00226AE0, &state);
    aglPs2RenderBeginState__FP13sceVif1Packet(RENDER_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(RENDER_PACKET, 0x47, 0x51001);
    aglPs2RenderEndState__FP13sceVif1Packet(RENDER_PACKET);
}
