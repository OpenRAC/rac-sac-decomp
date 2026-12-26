/* CaptureFB__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2 -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the picture into the bloom surface: first fills the target with the colour that is
 * taken off the picture, then draws the picture over it, so that only the bright parts stay.
 */

typedef unsigned int u128 __attribute__((mode(TI)));

/* A colour with one word per channel. */
typedef struct Color {
    int r, g, b, a;
} __attribute__((aligned(16))) Color;

typedef struct AglPs2BlitState {
    const Color *color;             /* 0x00 */
    unsigned char flags;            /* 0x04 */
    int mode;                       /* 0x08 */
    int field_0C;
    int field_10;
    int field_14;
    int field_18;
} AglPs2BlitState;

typedef struct PlatformGlobals {
    char pad_000[0x34C];
    int blitMode;                   /* 0x34C */
} PlatformGlobals;

typedef struct AglPostProcBloom {
    char pad_00[0x20];
    float red;                      /* 0x20 */
    float green;                    /* 0x24 */
    float blue;                     /* 0x28 */
} AglPostProcBloom;

typedef struct sceVif1Packet sceVif1Packet;
typedef struct AglPs2VramBuf AglPs2VramBuf;
extern PlatformGlobals gplatformGlobals;
extern void aglPs2RenderBeginState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(sceVif1Packet *packet, unsigned int state, unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderFullScreenQuadFill__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(sceVif1Packet *packet, const AglPs2VramBuf *target, const AglPs2BlitState *state);
extern void aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(sceVif1Packet *packet, const AglPs2VramBuf *source, const AglPs2VramBuf *target, const AglPs2BlitState *state);

static __inline__ void SetBlend(sceVif1Packet *packet, unsigned long blend)
{
    aglPs2RenderBeginState__FP13sceVif1Packet(packet);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(packet, 0x42, blend);
    aglPs2RenderEndState__FP13sceVif1Packet(packet);
}

static __inline__ void SetColor(Color *out, int r, int g, int b, int a)
{
    Color color = { r, g, b, a };

    *(u128 *)out = *(const u128 *)&color;
}

static __inline__ void InitBlitState(AglPs2BlitState *state, const Color *color, unsigned char flags, int mode)
{
    state->color = color;
    state->flags = flags;
    state->mode = mode;
    state->field_0C = 0;
    state->field_10 = 0;
}

void CaptureFB__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2(AglPostProcBloom *self, sceVif1Packet *packet, const AglPs2VramBuf *source, const AglPs2VramBuf *target)
{
    Color color;

    SetBlend(packet, 0x8000000064UL);
    SetColor(&color, self->red, self->green, self->blue, 0x80);
    {
        AglPs2BlitState state;

        InitBlitState(&state, &color, 0, gplatformGlobals.blitMode);
        state.field_14 = 0;
        state.field_18 = 0;
        aglPs2RenderFullScreenQuadFill__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(packet, target, &state);

        InitBlitState(&state, 0, 0, gplatformGlobals.blitMode);
        SetBlend(packet, 0x80000000A4UL);
        aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(packet, source, target, &state);
    }
}
