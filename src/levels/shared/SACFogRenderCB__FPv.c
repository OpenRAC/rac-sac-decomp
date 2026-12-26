/* SACFogRenderCB__FPv -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the distance fog as a stack of full screen quads, from the near depth to the far one. The
 * colour is built in a temporary first and then copied; its opacity is halved for the GS. The
 * depth of the state is set once with the default and then again for every layer.
 */

typedef struct sceVif1Packet sceVif1Packet;

typedef struct Color {
    int r, g, b, a;
} __attribute__((aligned(16))) Color;

typedef struct AglPs2VramBuf {
    unsigned int address;           /* 0x00 */
    int width;                      /* 0x04 */
    int height;                     /* 0x08 */
    char pad_0C[0x10];
} AglPs2VramBuf;

typedef struct AglPs2BlitState {
    const Color *color;             /* 0x00 */
    unsigned char flags;            /* 0x04 */
    unsigned int depth;             /* 0x08 */
    int field_0C;                   /* 0x0C */
    int field_10;                   /* 0x10 */
    int field_14;                   /* 0x14 */
    int field_18;                   /* 0x18 */
} AglPs2BlitState;

typedef struct FogRGBA {
    unsigned char r, g, b, a;
} FogRGBA;

typedef struct FogParams {
    unsigned char enabled;          /* 0x00 */
    unsigned char numLayers;        /* 0x01 */
    FogRGBA color;                  /* 0x02 */
    float start;                    /* 0x08 */
    float end;                      /* 0x0C */
} FogParams;

typedef struct AglRenderTarget {
    char pad_00[0x54];
    FogParams fog;                  /* 0x54 */
} AglRenderTarget;

typedef struct PlatformGlobals {
    char pad_000[0x34C];
    unsigned int depth;             /* 0x34C */
    char pad_350[0x20];
    AglPs2VramBuf buffers[2];       /* 0x370 */
    char pad_3A8[0x80];
    unsigned char frame;            /* 0x428 */
} PlatformGlobals;

/* The packet in the scratchpad. */
#define PACKET ((sceVif1Packet *)0x70000010)

extern PlatformGlobals gplatformGlobals;
extern AglRenderTarget *_12AglRenderMgr$s_pRenderTarget;
extern unsigned char D_L01_0024D578;

extern void aglPs2RenderBeginState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(sceVif1Packet *packet, unsigned int state, unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(sceVif1Packet *packet);
extern int CalcGsZ__C15AglRenderTargetf(const AglRenderTarget *self, float z);
extern void aglPs2RenderFullScreenQuadFill__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(sceVif1Packet *packet, const AglPs2VramBuf *target, const AglPs2BlitState *state);

static __inline__ void InitBlitState(AglPs2BlitState *state, const Color *color, unsigned char flags, unsigned int depth)
{
    state->color = color;
    state->flags = flags;
    state->depth = depth;
    state->field_0C = 0;
    state->field_10 = 0;
    state->field_14 = 0;
    state->field_18 = 0;
}

static __inline__ const AglPs2VramBuf *GetBuffer(const PlatformGlobals *globals)
{
    return globals->frame ? &globals->buffers[1] : &globals->buffers[0];
}

void SACFogRenderCB__FPv(void *data)
{
    AglRenderTarget *target = _12AglRenderMgr$s_pRenderTarget;
    const FogParams *fog = &target->fog;

    if (fog->enabled && !D_L01_0024D578) {
        const FogRGBA *fogColor = &fog->color;
        float z = fog->start;
        float end = fog->end;
        unsigned int numLayers = fog->numLayers;

        aglPs2RenderBeginState__FP13sceVif1Packet(PACKET);
        aglPs2RenderSetState__FP13sceVif1PacketUiUl(PACKET, 0x42, 0x44);
        aglPs2RenderSetState__FP13sceVif1PacketUiUl(PACKET, 0x47, 0x51001);
        aglPs2RenderEndState__FP13sceVif1Packet(PACKET);
        {
            Color color = { fogColor->r, fogColor->g, fogColor->b, fogColor->a >> 1 };
            AglPs2BlitState state;
            const AglPs2VramBuf *buffer;
            float step;
            unsigned int i;

            InitBlitState(&state, &color, 0, gplatformGlobals.depth);
            buffer = GetBuffer(&gplatformGlobals);
            step = (end - z) / (int)numLayers;
            for (i = 0; i < numLayers; i++) {
                state.depth = CalcGsZ__C15AglRenderTargetf(target, -z);
                aglPs2RenderFullScreenQuadFill__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(PACKET, buffer, &state);
                z += step;
            }
        }
    }
}
