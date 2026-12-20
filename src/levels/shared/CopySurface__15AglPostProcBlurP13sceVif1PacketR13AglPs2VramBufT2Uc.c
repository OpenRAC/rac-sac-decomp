/* CopySurface__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2Uc -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies one VRAM surface onto another with a full-screen quad, using a
 * blit state that only carries the given flag byte and the default mode.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CopySurface__16AglPostProcBloomP13sceVif1PacketR13AglPs2VramBufT2Uc.c.
 */

struct AglPostProcBlur;
struct sceVif1Packet;
struct AglPs2VramBuf;

struct AglPs2BlitState {
    int field_00;          /* 0x00 */
    unsigned char flag;    /* 0x04 */
    char pad_05[3];
    int mode;              /* 0x08 */
    int field_0C;          /* 0x0C */
    int field_10;          /* 0x10 */
    int field_14;          /* 0x14 */
    int field_18;          /* 0x18 */
};

extern int D_FE_0022686C;

extern void aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(
    struct sceVif1Packet *packet, struct AglPs2VramBuf *dst, struct AglPs2VramBuf *src,
    struct AglPs2BlitState *state);

void CopySurface__15AglPostProcBlurP13sceVif1PacketR13AglPs2VramBufT2Uc(
    struct AglPostProcBlur *self, struct sceVif1Packet *packet, struct AglPs2VramBuf *dst,
    struct AglPs2VramBuf *src, unsigned char flag)
{
    struct AglPs2BlitState state;

    state.mode = D_FE_0022686C;
    state.flag = flag;
    state.field_00 = 0;
    state.field_0C = 0;
    state.field_10 = 0;
    state.field_14 = 0;
    state.field_18 = 0;
    aglPs2RenderFullScreenQuadDraw__FP13sceVif1PacketRC13AglPs2VramBufT1RC15AglPs2BlitState(
        packet, dst, src, &state);
}
