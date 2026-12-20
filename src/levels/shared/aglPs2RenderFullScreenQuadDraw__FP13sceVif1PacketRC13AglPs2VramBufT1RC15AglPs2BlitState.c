/* aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a full-screen quad through the PS2 VIF packet: opens the render
 * state, sets the destination and source buffer states, closes the state,
 * then draws either the jittered or the plain blit sprite depending on the
 * blit state's flag bit 0.
 */

struct AglPs2BlitState {
    unsigned char pad_00[0x04];   /* 0x00 */
    unsigned char flags;          /* 0x04 bit 0: jittered sprite */
};

extern void aglPs2RenderBeginState__FP13sceVif1Packet(void *packet);
extern void aglPs2RenderSetDstState__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(void *packet, void *vram, void *state);
extern void aglPs2RenderSetSrcState__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(void *packet, void *vram, void *state);
extern void aglPs2RenderEndState__FP13sceVif1Packet(void *packet);
extern void aglPs2RenderFullScreenQuadJitterSprite__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(void *packet, void *vramA, void *vramB, void *state);
extern void aglPs2RenderFullScreenQuadBlitSprite__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(void *packet, void *vramA, void *vramB, void *state);

void aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(void *packet, void *vramA, void *vramB, void *state)
{
    aglPs2RenderBeginState__FP13sceVif1Packet(packet);
    aglPs2RenderSetDstState__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(packet, vramB, state);
    aglPs2RenderSetSrcState__FP13sceVif1PacketRC13AglPs2VramBufRC15AglPs2BlitState(packet, vramA, state);
    aglPs2RenderEndState__FP13sceVif1Packet(packet);
    if (((struct AglPs2BlitState *)state)->flags & 1) {
        aglPs2RenderFullScreenQuadJitterSprite__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(packet, vramA, vramB, state);
    } else {
        aglPs2RenderFullScreenQuadBlitSprite__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(packet, vramA, vramB, state);
    }
}
