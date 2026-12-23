/* Render_RGB__17AglStencilShadowsUlPA3_i -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the accumulated shadows over the frame: fills the shadow buffer with a constant
 * colour, except for the top bit of each colour channel, then draws a full-screen quad of
 * the given colour with the given blend mode.
 */

typedef struct sceVif1Packet sceVif1Packet;
typedef struct AglStencilShadows AglStencilShadows;

typedef struct AglPs2VramBuf {
    unsigned int address;           /* 0x00 */
    unsigned int width;             /* 0x04 */
    char pad_08[0x10];
    unsigned int format;            /* 0x18 */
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
    unsigned char bufferIndex;      /* 0x428 */
    char pad_429[0x2F];
    unsigned long frame;            /* 0x458 */
} PlatformGlobals;

#define SPR_PACKET ((sceVif1Packet *)0x70000010)

extern PlatformGlobals gplatformGlobals;
extern AglPs2VramBuf D_FE_00226AE0;
extern const int D_FE_00109D00[];

extern void aglPs2RenderBeginState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(sceVif1Packet *packet, unsigned int state,
                                                        unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderFullScreenQuadFill__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(
    sceVif1Packet *packet, const AglPs2VramBuf *dst, const AglPs2BlitState *state);
extern void aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(
    sceVif1Packet *packet, const AglPs2VramBuf *dst, const AglPs2VramBuf *src,
    const AglPs2BlitState *state);

static __inline__ void SetColorClamp(sceVif1Packet *packet, int enable)
{
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(packet, 0x46, enable);
}

/* Frame register value of a buffer, with the top bit of red, green and blue protected. */
static __inline__ unsigned long MakeFrame(const AglPs2VramBuf *buffer)
{
    unsigned int page = buffer->address >> 11;
    unsigned int width = buffer->width >> 6;
    unsigned long frame;

    if (width == 0)
        width = 1;
    frame = page;
    frame |= (unsigned long)width << 16;
    frame |= (unsigned long)buffer->format << 24;
    frame |= 0x808080UL << 32;
    return frame;
}

static __inline__ void InitBlitState(AglPs2BlitState *state, const int *color, int flags)
{
    state->mode = gplatformGlobals.blitMode;
    state->color = color;
    state->flags = flags;
    state->field_0C = 0;
    state->field_10 = 0;
    state->field_14 = 0;
    state->field_18 = 0;
}

static __inline__ const AglPs2VramBuf *GetBuffer(const PlatformGlobals *globals)
{
    return globals->bufferIndex == 0 ? &globals->buffers[0] : &globals->buffers[1];
}

void Render_RGB__17AglStencilShadowsUlPA3_i(AglStencilShadows *self, unsigned long blend,
                                            const int *color)
{
    AglPs2BlitState state;

    aglPs2RenderBeginState__FP13sceVif1Packet(SPR_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SPR_PACKET, 0x42, 0x8000000064UL);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SPR_PACKET, 0x47, 0x31001);
    SetColorClamp(SPR_PACKET, 1);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SPR_PACKET, 0x4C, MakeFrame(&D_FE_00226AE0));
    aglPs2RenderEndState__FP13sceVif1Packet(SPR_PACKET);
    InitBlitState(&state, D_FE_00109D00, 2);
    aglPs2RenderFullScreenQuadFill__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(
        SPR_PACKET, &D_FE_00226AE0, &state);
    aglPs2RenderBeginState__FP13sceVif1Packet(SPR_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SPR_PACKET, 0x4C, gplatformGlobals.frame);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SPR_PACKET, 0x47, 0x31001);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(SPR_PACKET, 0x42, blend);
    aglPs2RenderEndState__FP13sceVif1Packet(SPR_PACKET);
    InitBlitState(&state, color, 0);
    aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(
        SPR_PACKET, &D_FE_00226AE0, GetBuffer(&gplatformGlobals), &state);
}
