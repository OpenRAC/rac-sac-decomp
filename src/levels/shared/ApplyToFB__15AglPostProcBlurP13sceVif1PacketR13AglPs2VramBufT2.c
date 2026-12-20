/* ApplyToFB__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2 -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies the blur result to the framebuffer: scales the blur strength into
 * a shared scratch word, builds a blit state on the stack and draws a
 * full-screen quad between the two VRAM buffers.
 */

typedef struct sceVif1Packet sceVif1Packet;
typedef struct AglPs2VramBuf AglPs2VramBuf;

typedef struct AglPs2BlitState {
    void *source;              /* 0x00 */
    unsigned char flags;       /* 0x04 */
    char pad_05[3];
    unsigned int value;        /* 0x08 */
    int pad_0C[4];             /* 0x0C..0x1B */
} AglPs2BlitState;

typedef struct AglPostProcBlur {
    char pad_00[0x18];
    float strength;            /* 0x18 */
} AglPostProcBlur;

extern char D_FE_00109CD0[];
extern unsigned int D_FE_0022686C;

extern void aglPs2RenderBeginState__FP13sceVif1Packet(sceVif1Packet *pkt);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(sceVif1Packet *pkt, unsigned int reg,
                                                       unsigned long long data);
extern void aglPs2RenderEndState__FP13sceVif1Packet(sceVif1Packet *pkt);
extern void aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(
    sceVif1Packet *pkt, AglPs2VramBuf *src, AglPs2VramBuf *dst, AglPs2BlitState *state);

void ApplyToFB__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2(AglPostProcBlur *self,
    sceVif1Packet *pkt, AglPs2VramBuf *src, AglPs2VramBuf *dst)
{
    AglPs2BlitState state;
    char *scratch;
    unsigned int value;
    int scaled;


    scaled = (int)(self->strength * 128.0f);
    scratch = D_FE_00109CD0;
    value = D_FE_0022686C;
    state.source = scratch;
    state.value = value;
    *(int *)(scratch + 0x0C) = scaled;
    state.flags = 0;
    state.pad_0C[0] = 0;
    state.pad_0C[1] = 0;
    state.pad_0C[2] = 0;
    state.pad_0C[3] = 0;

    aglPs2RenderBeginState__FP13sceVif1Packet(pkt);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(pkt, 0x42,
        ((unsigned long long)*(int *)(scratch + 0x0C) << 32) | 0x64);
    aglPs2RenderEndState__FP13sceVif1Packet(pkt);
    aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(
        pkt, src, dst, &state);
}
