/* AglStencilShadows_DisplayZBuffer__Fv -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the depth buffer over the whole frame buffer, for debugging the
 * stencil shadows.
 */

struct sceVif1Packet;

struct AglPs2VramBuf {
    char pad_00[0x1C];
};

struct AglPs2BlitState {
    const void *field_00;       /* 0x00 */
    unsigned char flags;        /* 0x04 */
    int mode;                   /* 0x08 */
    int field_0C;               /* 0x0C */
    int field_10;               /* 0x10 */
    int field_14;               /* 0x14 */
    int field_18;               /* 0x18 */
};

typedef struct PlatformGlobals {
    char pad_000[0x34C];
    int field_34C;                      /* 0x34C */
    char pad_350[0x20];
    struct AglPs2VramBuf frame0;        /* 0x370 */
    struct AglPs2VramBuf frame1;        /* 0x38C */
    struct AglPs2VramBuf depth;         /* 0x3A8 */
    char pad_3C4[0x64];
    unsigned char frameIndex;           /* 0x428 */
} PlatformGlobals;

#define VIF1_PACKET ((struct sceVif1Packet *)0x70000010)

extern PlatformGlobals gplatformGlobals;
extern const char D_FE_00109CF0[];

extern void aglPs2RenderBeginState__FP13sceVif1Packet(struct sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(struct sceVif1Packet *packet, unsigned int state, unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(struct sceVif1Packet *packet);
extern void aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(
    struct sceVif1Packet *packet, struct AglPs2VramBuf *src, struct AglPs2VramBuf *dst, struct AglPs2BlitState *state);

static __inline__ struct AglPs2VramBuf *GetFrame(PlatformGlobals *globals)
{
    return globals->frameIndex == 0 ? &globals->frame0 : &globals->frame1;
}

void AglStencilShadows_DisplayZBuffer__Fv(void)
{
    struct AglPs2BlitState state;
    struct AglPs2VramBuf *dst = GetFrame(&gplatformGlobals);
    struct AglPs2VramBuf *src = &gplatformGlobals.depth;

    aglPs2RenderBeginState__FP13sceVif1Packet(VIF1_PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(VIF1_PACKET, 0x42, 0x8000000064L);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(VIF1_PACKET, 0x47, 0x31001);
    aglPs2RenderEndState__FP13sceVif1Packet(VIF1_PACKET);
    state.field_00 = D_FE_00109CF0;
    state.flags = 0;
    state.mode = gplatformGlobals.field_34C;
    state.field_0C = 0;
    state.field_10 = 0;
    state.field_14 = 0;
    state.field_18 = 0;
    aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(VIF1_PACKET, src, dst, &state);
}
