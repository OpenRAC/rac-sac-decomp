/* ApplyToFB__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2 -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the bloom surface to the picture. The strength of the effect gives the opacity; from a
 * strength of 12 on the grey of the drawing colour is made brighter too.
 */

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
    char pad_00[0x30];
    float strength;                 /* 0x30 */
} AglPostProcBloom;

typedef struct sceVif1Packet sceVif1Packet;
typedef struct AglPs2VramBuf AglPs2VramBuf;
extern PlatformGlobals gplatformGlobals;
extern void aglPs2RenderBeginState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(sceVif1Packet *packet, unsigned int state, unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(sceVif1Packet *packet, const AglPs2VramBuf *source, const AglPs2VramBuf *target, const AglPs2BlitState *state);

static __inline__ int Min(const int *a, const int *b)
{
    return *a < *b ? *a : *b;
}

/* No channel goes over 255. */
static __inline__ int Limit(int value)
{
    int limit = 255;

    return Min(&value, &limit);
}

/* The opacity for a strength: 6 is the full opacity of 128. */
static __inline__ int ToByte(const float *strength)
{
    float value = *strength;

    value *= 0.166666672f;
    value *= 128.0f;
    return Limit((int)value);
}

void ApplyToFB__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2(AglPostProcBloom *self, sceVif1Packet *packet, const AglPs2VramBuf *source, const AglPs2VramBuf *target)
{
    int alpha = ToByte(&self->strength);
    Color color = { 0x80, 0x80, 0x80, alpha };
    AglPs2BlitState state;

    if (self->strength >= 12.0f) {
        color.r = color.g = color.b = Limit((int)(self->strength * 10.666667f));
    }
    state.color = &color;
    state.flags = 0;
    state.mode = gplatformGlobals.blitMode;
    state.field_0C = 0;
    state.field_10 = 0;
    state.field_14 = 0;
    state.field_18 = 0;
    aglPs2RenderBeginState__FP13sceVif1Packet(packet);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(packet, 0x42, ((unsigned long)color.a << 32) | 0x68);
    aglPs2RenderEndState__FP13sceVif1Packet(packet);
    aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(packet, source, target, &state);
}
